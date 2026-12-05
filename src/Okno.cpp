#include "Okno.h"
#include <wx/dir.h>
#include <wx/filename.h>
#include <wx/dcbuffer.h>
#include <wx/dcmemory.h>
#include <wx/graphics.h>
#include <wx/display.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>

Okno::Okno(const Konfiguracja& k)
	: wxFrame(NULL, wxID_ANY, "Pokaz slajdow"), cfg(k), timer(this)
{
	srand(time(NULL));
	SetBackgroundStyle(wxBG_STYLE_PAINT);
	int nr = cfg.monitor >= 0 && cfg.monitor < (int)wxDisplay::GetCount() ? cfg.monitor : 0;
	wxRect ekran = wxDisplay(nr).GetGeometry();
	W = ekran.width;
	H = ekran.height;
	SetSize(ekran);

	if (!cfg.tlo.empty() && wxFileExists(cfg.tlo))
	{
		tloObraz.LoadFile(cfg.tlo);
		tloObraz.Rescale(W, H, wxIMAGE_QUALITY_HIGH);
	}
	else
	{
		tloObraz.Create(W, H);
		tloObraz.SetRGB(wxRect(0, 0, W, H), cfg.kolorTla.Red(), cfg.kolorTla.Green(), cfg.kolorTla.Blue());
	}

	WczytajListe();
	if (zdjecia.empty())
	{
		wxMessageBox("Brak zdjec w katalogu!");
		return;
	}

	Bind(wxEVT_TIMER, &Okno::OnTimer, this);
	Bind(wxEVT_PAINT, &Okno::OnPaint, this);
	Bind(wxEVT_CHAR_HOOK, &Okno::OnKey, this);

	double t = 0;
	int ile = cfg.tryb == "losowy" ? 1 : (int)cfg.sloty.size();
	for (int i = 0; i < ile; i++)
	{
		DodajZdjecie(t);
		t += 0.3;
	}
	ostatniaZmiana = 0;
	ShowFullScreen(true);
	Rysuj(0);
	timer.Start(30);
	ok = true;
}

void Okno::WczytajListe()
{
	wxString katalog = cfg.katalog.empty() ? wxGetCwd() : cfg.katalog;
	if (cfg.tryb == "lista")
	{
		for (auto p : cfg.lista)
		{
			if (!cfg.katalog.empty()) p.plik = katalog + wxFILE_SEP_PATH + p.plik;
			if (wxFileExists(p.plik)) zdjecia.push_back(p);
		}
		return;
	}
	wxArrayString pliki;
	wxDir::GetAllFiles(katalog, &pliki, "", wxDIR_FILES);
	pliki.Sort();
	for (auto& p : pliki)
	{
		wxFileName f(p);
		wxString ext = f.GetExt().Lower();
		if (ext != "jpg" && ext != "jpeg" && ext != "png" && ext != "bmp") continue;
		if (f.GetFullName() == wxFileName(cfg.tlo).GetFullName()) continue;
		if (f.GetFullName() == wxFileName(cfg.plikRamki).GetFullName()) continue;
		Pozycja poz;
		poz.plik = p;
		poz.slot = -1;
		zdjecia.push_back(poz);
	}
}

wxImage Okno::ZrobOdbitke(const wxString& plik, int maxW, int maxH, const wxString& podpis)
{
	wxImage zdj;
	if (!zdj.LoadFile(plik)) return wxImage();

	int b = cfg.ramka == "brak" ? 0 : cfg.szerokoscRamki;
	int dol = cfg.ramka == "polaroid" ? b * 4 : b;
	double skala = std::min(double(maxW - 2 * b) / zdj.GetWidth(), double(maxH - b - dol) / zdj.GetHeight());
	int w = int(zdj.GetWidth() * skala);
	int h = int(zdj.GetHeight() * skala);
	zdj.Rescale(w, h, wxIMAGE_QUALITY_HIGH);

	wxImage odb(w + 2 * b, h + b + dol);
	odb.SetRGB(wxRect(0, 0, odb.GetWidth(), odb.GetHeight()), cfg.kolorRamki.Red(), cfg.kolorRamki.Green(), cfg.kolorRamki.Blue());
	odb.Paste(zdj, b, b);

	if (cfg.ramka == "plik" && wxFileExists(cfg.plikRamki))
	{
		wxImage r;
		r.LoadFile(cfg.plikRamki);
		r.Rescale(odb.GetWidth(), odb.GetHeight(), wxIMAGE_QUALITY_HIGH);
		for (int y = 0; y < odb.GetHeight(); y++)
			for (int x = 0; x < odb.GetWidth(); x++)
			{
				double a;
				if (r.HasAlpha()) a = r.GetAlpha(x, y) / 255.0;
				else a = (x < b || y < b || x >= w + b || y >= h + b) ? 1.0 : 0.0;
				double kr = r.GetRed(x, y) * cfg.kolorRamki.Red() / 255.0;
				double kg = r.GetGreen(x, y) * cfg.kolorRamki.Green() / 255.0;
				double kb = r.GetBlue(x, y) * cfg.kolorRamki.Blue() / 255.0;
				odb.SetRGB(x, y,
					kr * a + odb.GetRed(x, y) * (1 - a),
					kg * a + odb.GetGreen(x, y) * (1 - a),
					kb * a + odb.GetBlue(x, y) * (1 - a));
			}
	}

	if (!podpis.empty())
	{
		wxBitmap bmp(odb);
		wxMemoryDC dc(bmp);
		wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
		int rozmiar = std::max(10, H / 45);
		wxFont font(wxFontInfo(wxSize(0, rozmiar)).Family(wxFONTFAMILY_SWISS));
		double tw, th;
		if (cfg.ramka == "polaroid")
		{
			gc->SetFont(font, wxColour(40, 40, 40));
			gc->GetTextExtent(podpis, &tw, &th);
			gc->DrawText(podpis, (odb.GetWidth() - tw) / 2, h + b + (dol - th) / 2);
		}
		else
		{
			gc->SetFont(font, *wxWHITE);
			gc->GetTextExtent(podpis, &tw, &th);
			gc->SetBrush(wxBrush(wxColour(0, 0, 0, 140)));
			gc->SetPen(*wxTRANSPARENT_PEN);
			gc->DrawRectangle(b, b + h - th * 1.6, w, th * 1.6);
			gc->DrawText(podpis, (odb.GetWidth() - tw) / 2, b + h - th * 1.3);
		}
		delete gc;
		dc.SelectObject(wxNullBitmap);
		odb = bmp.ConvertToImage();
	}
	odb.InitAlpha();
	return odb;
}

void Okno::DodajZdjecie(double t)
{
	Pozycja poz = zdjecia[numer % zdjecia.size()];
	numer++;

	Obiekt o;
	o.start = t;
	o.znika = false;
	o.startZnikania = 0;
	double kat;
	int maxW, maxH;

	if (cfg.tryb == "losowy")
	{
		maxW = maxH = H * 2 / 5;
		kat = rand() % 61 - 30;
		o.x = W / 5 + rand() % (W * 3 / 5);
		o.y = H / 5 + rand() % (H * 3 / 5);
		o.slot = -1;
	}
	else
	{
		int s = poz.slot >= 0 && poz.slot < (int)cfg.sloty.size() ? poz.slot : nastepnySlot;
		nastepnySlot = (s + 1) % cfg.sloty.size();
		Slot& sl = cfg.sloty[s];
		maxW = int(sl.w * W);
		maxH = int(sl.h * H);
		kat = sl.kat;
		o.x = int(sl.x * W);
		o.y = int(sl.y * H);
		o.slot = s;
	}

	wxImage odb = ZrobOdbitke(poz.plik, maxW, maxH, poz.podpis);
	if (!odb.IsOk()) return;
	o.obraz = odb.Rotate(kat * M_PI / 180.0, wxPoint(odb.GetWidth() / 2, odb.GetHeight() / 2), true);

	int widoczne = 0;
	for (auto& s : obiekty)
	{
		if (s.znika) continue;
		if (cfg.tryb != "losowy" && s.slot == o.slot)
		{
			s.znika = true;
			s.startZnikania = t;
		}
		else widoczne++;
	}
	if (cfg.tryb == "losowy" && widoczne >= cfg.maksZdjec)
	{
		for (auto& s : obiekty)
			if (!s.znika)
			{
				s.znika = true;
				s.startZnikania = t;
				break;
			}
	}
	obiekty.push_back(o);
}

void Okno::Nakladaj(wxImage& cel, const wxImage& obraz, int cx, int cy, double alfa)
{
	int x0 = cx - obraz.GetWidth() / 2;
	int y0 = cy - obraz.GetHeight() / 2;
	unsigned char* d = cel.GetData();
	const unsigned char* s = obraz.GetData();
	const unsigned char* a = obraz.GetAlpha();
	for (int y = 0; y < obraz.GetHeight(); y++)
	{
		int ty = y0 + y;
		if (ty < 0 || ty >= H) continue;
		for (int x = 0; x < obraz.GetWidth(); x++)
		{
			int tx = x0 + x;
			if (tx < 0 || tx >= W) continue;
			int i = y * obraz.GetWidth() + x;
			double al = (a ? a[i] / 255.0 : 1.0) * alfa;
			if (al <= 0) continue;
			int j = (ty * W + tx) * 3;
			for (int k = 0; k < 3; k++)
				d[j + k] = (unsigned char)(s[i * 3 + k] * al + d[j + k] * (1 - al));
		}
	}
}

void Okno::Rysuj(double t)
{
	wxImage obraz = tloObraz.Copy();
	for (auto& o : obiekty)
	{
		double alfa = 1.0;
		double p = cfg.przejscie > 0 ? (t - o.start) / cfg.przejscie : 1.0;
		if (p < 1) alfa = std::max(0.0, p);
		if (o.znika && cfg.przejscie > 0) alfa *= std::max(0.0, 1 - (t - o.startZnikania) / cfg.przejscie);

		if (cfg.tryb == "losowy" && p < 1)
		{
			double skala = 1 + 0.6 * (1 - p) * (1 - p);
			wxImage duzy = o.obraz.Scale(int(o.obraz.GetWidth() * skala), int(o.obraz.GetHeight() * skala), wxIMAGE_QUALITY_BILINEAR);
			Nakladaj(obraz, duzy, o.x, o.y - int((1 - p) * 80), alfa);
		}
		else Nakladaj(obraz, o.obraz, o.x, o.y, alfa);
	}
	klatka = wxBitmap(obraz);
	Refresh(false);
}

void Okno::OnTimer(wxTimerEvent& e)
{
	double t = zegar.Time() / 1000.0;
	if (t - ostatniaZmiana >= cfg.interwal)
	{
		DodajZdjecie(t);
		ostatniaZmiana = t;
	}

	bool animacja = false;
	for (auto& o : obiekty)
		if (t - o.start < cfg.przejscie + 0.1 || o.znika) animacja = true;

	obiekty.erase(std::remove_if(obiekty.begin(), obiekty.end(), [&](const Obiekt& o)
		{ return o.znika && t - o.startZnikania > cfg.przejscie; }), obiekty.end());

	if (animacja) Rysuj(t);
}

void Okno::OnPaint(wxPaintEvent& e)
{
	wxAutoBufferedPaintDC dc(this);
	if (klatka.IsOk()) dc.DrawBitmap(klatka, 0, 0);
}

void Okno::OnKey(wxKeyEvent& e)
{
	if (e.GetKeyCode() == WXK_ESCAPE) Close();
	else e.Skip();
}
