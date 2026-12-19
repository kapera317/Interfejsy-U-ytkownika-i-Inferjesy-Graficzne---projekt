#include "Okno.h"
#include <wx/dir.h>
#include <wx/filename.h>
#include <wx/dcbuffer.h>
#include <wx/dcmemory.h>
#include <wx/graphics.h>
#include <wx/display.h>
#include <algorithm>
#include <cmath>

Okno::Okno(const Konfiguracja& k)
	: wxFrame(NULL, wxID_ANY, "Pokaz slajdow"), cfg(k), timer(this)
{
	// panel na cale okno: na nim rysujemy i on odbiera klawisze
	// (samo okno bez kontrolek nie dostaje fokusu klawiatury)
	plotno = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxWANTS_CHARS);
	plotno->SetBackgroundStyle(wxBG_STYLE_PAINT);
	// pokaz zawsze na monitorze glownym
	unsigned nr = 0;
	for (unsigned i = 0; i < wxDisplay::GetCount(); i++)
		if (wxDisplay(i).IsPrimary()) nr = i;
	wxRect ekran = wxDisplay(nr).GetGeometry();
	W = ekran.width;
	H = ekran.height;
	SetSize(ekran);

	if (!cfg.tlo.empty())
	{
		if (wxFileExists(cfg.tlo) && tloObraz.LoadFile(cfg.tlo))
			tloObraz.Rescale(W, H, wxIMAGE_QUALITY_HIGH);
		else
			cfg.bledy.Add("nie mozna wczytac tla: " + cfg.tlo);
	}
	if (!tloObraz.IsOk())
	{
		tloObraz.Create(W, H);
		wxColour k = Konfiguracja::KOLOR_TLA;
		tloObraz.SetRGB(wxRect(0, 0, W, H), k.Red(), k.Green(), k.Blue());
	}

	if (cfg.ramka && cfg.typRamki == "ozdobna")
	{
		if (!wxFileExists(Konfiguracja::PLIK_RAMKI) || !obrazRamki.LoadFile(Konfiguracja::PLIK_RAMKI))
			cfg.bledy.Add("nie mozna wczytac ramki ozdobnej: " + Konfiguracja::PLIK_RAMKI + " (uzyta zwykla ramka)");
	}

	WczytajListe();
	if (!cfg.bledy.empty())
	{
		wxString tekst = "Problemy w konfiguracji:\n\n";
		for (auto& b : cfg.bledy) tekst += "- " + b + "\n";
		wxMessageBox(tekst, "Pokaz slajdow", wxICON_WARNING);
	}
	if (zdjecia.empty())
	{
		wxMessageBox("Brak zdjec w katalogu " + Konfiguracja::KATALOG + "!");
		return;
	}

	Bind(wxEVT_TIMER, &Okno::OnTimer, this);
	plotno->Bind(wxEVT_PAINT, &Okno::OnPaint, this);
	Bind(wxEVT_CHAR_HOOK, &Okno::OnKey, this);   // Escape = wyjscie

	double t = 0;
	for (size_t i = 0; i < cfg.sloty.size(); i++)
	{
		DodajZdjecie(t);
		t += 0.3;
	}
	ostatniaZmiana = 0;
	czas = 0;
	ShowFullScreen(true);
	Raise();
	plotno->SetFocus();
	Rysuj(0);
	// zegar liczy od zera dopiero teraz, gdy wszystko jest gotowe
	zegar.Start();
	poprzedniTick = 0;
	timer.Start(30);
	ok = true;
}

void Okno::WczytajListe()
{
	wxString katalog = Konfiguracja::KATALOG;
	if (!cfg.kolejnosc.empty())
	{
		// kolejnosc z pliku .cfg (linie "zdjecie = ...")
		for (auto z : cfg.kolejnosc)
		{
			z.plik = katalog + wxFILE_SEP_PATH + z.plik;
			if (wxFileExists(z.plik)) zdjecia.push_back(z);
			else cfg.bledy.Add("nie ma zdjecia: " + z.plik);
		}
		return;
	}
	// brak kolejnosci w .cfg: wszystkie zdjecia z folderu alfabetycznie
	if (!wxDirExists(katalog)) return;
	wxArrayString pliki;
	wxDir::GetAllFiles(katalog, &pliki, "", wxDIR_FILES);
	pliki.Sort();
	for (auto& p : pliki)
	{
		wxFileName f(p);
		wxString ext = f.GetExt().Lower();
		if (ext != "jpg" && ext != "jpeg" && ext != "png" && ext != "bmp") continue;
		if (!cfg.tlo.empty() && f.GetFullName() == wxFileName(cfg.tlo).GetFullName()) continue;
		Zdjecie z;
		z.plik = p;
		zdjecia.push_back(z);
	}
}

wxImage Okno::ZrobOdbitke(const wxString& plik, int maxW, int maxH, const wxString& podpis)
{
	wxImage zdj;
	if (!zdj.LoadFile(plik)) return wxImage();

	bool ozdobna = cfg.ramka && cfg.typRamki == "ozdobna" && obrazRamki.IsOk();
	int b = 0;
	if (cfg.ramka) b = cfg.typRamki == "ozdobna" ? Konfiguracja::SZER_OZDOBNA : Konfiguracja::SZER_POLAROID;
	int dol = cfg.ramka && cfg.typRamki == "polaroid" ? b * 4 : b;
	double skala = std::min(double(maxW - 2 * b) / zdj.GetWidth(), double(maxH - b - dol) / zdj.GetHeight());
	int w = std::max(1, int(zdj.GetWidth() * skala));
	int h = std::max(1, int(zdj.GetHeight() * skala));
	zdj.Rescale(w, h, wxIMAGE_QUALITY_HIGH);

	wxImage odb(w + 2 * b, h + b + dol);
	wxColour k = cfg.kolorRamki;
	odb.SetRGB(wxRect(0, 0, odb.GetWidth(), odb.GetHeight()), k.Red(), k.Green(), k.Blue());
	odb.Paste(zdj, b, b);

	if (ozdobna)
	{
		// obraz ramki skalowany do odbitki, barwiony kolorem ramki (white = oryginalne kolory)
		wxImage r = obrazRamki.Scale(odb.GetWidth(), odb.GetHeight(), wxIMAGE_QUALITY_HIGH);
		for (int y = 0; y < odb.GetHeight(); y++)
			for (int x = 0; x < odb.GetWidth(); x++)
			{
				double a;
				if (r.HasAlpha()) a = r.GetAlpha(x, y) / 255.0;
				else a = (x < b || y < b || x >= w + b || y >= h + b) ? 1.0 : 0.0;
				double kr = r.GetRed(x, y) * k.Red() / 255.0;
				double kg = r.GetGreen(x, y) * k.Green() / 255.0;
				double kb = r.GetBlue(x, y) * k.Blue() / 255.0;
				odb.SetRGB(x, y,
					kr * a + odb.GetRed(x, y) * (1 - a),
					kg * a + odb.GetGreen(x, y) * (1 - a),
					kb * a + odb.GetBlue(x, y) * (1 - a));
			}
	}
	if (!podpis.empty()) RysujPodpis(odb, podpis, b, w, h, dol);
	odb.InitAlpha();
	return odb;
}

// podpis: na dolnym pasku polaroidu, w pozostalych przypadkach na polprzezroczystym
// pasku u dolu zdjecia
void Okno::RysujPodpis(wxImage& odb, const wxString& podpis, int b, int w, int h, int dol)
{
	bool polaroid = cfg.ramka && cfg.typRamki == "polaroid";
	wxBitmap bmp(odb);
	wxMemoryDC dc(bmp);
	wxGraphicsContext* gc = wxGraphicsContext::Create(dc);
	if (!gc) return;

	// wysokosc czcionki: wedlug paska polaroidu albo wysokosci zdjecia
	int rozmiar = polaroid ? int(dol * 0.45) : std::min(h / 12, H / 40);
	rozmiar = std::max(10, rozmiar);
	double tw = 0, th = 0;
	for (;;)
	{
		gc->SetFont(wxFont(wxFontInfo(wxSize(0, rozmiar)).Family(wxFONTFAMILY_SWISS)), *wxBLACK);
		gc->GetTextExtent(podpis, &tw, &th);
		if (tw <= w - 10 || rozmiar <= 8) break;   // za dlugi tekst -> mniejsza czcionka
		rozmiar--;
	}

	if (polaroid)
	{
		// ciemny tekst na jasnej ramce, jasny na ciemnej
		wxColour k = cfg.kolorRamki;
		double jasnosc = 0.299 * k.Red() + 0.587 * k.Green() + 0.114 * k.Blue();
		wxColour kolorTekstu = jasnosc > 140 ? wxColour(40, 40, 40) : wxColour(245, 245, 245);
		gc->SetFont(wxFont(wxFontInfo(wxSize(0, rozmiar)).Family(wxFONTFAMILY_SWISS)), kolorTekstu);
		gc->DrawText(podpis, (odb.GetWidth() - tw) / 2, b + h + (dol - th) / 2);
	}
	else
	{
		double pasek = th * 1.6;
		gc->SetBrush(wxBrush(wxColour(0, 0, 0, 140)));
		gc->SetPen(*wxTRANSPARENT_PEN);
		gc->DrawRectangle(b, b + h - pasek, w, pasek);
		gc->SetFont(wxFont(wxFontInfo(wxSize(0, rozmiar)).Family(wxFONTFAMILY_SWISS)), *wxWHITE);
		gc->DrawText(podpis, (odb.GetWidth() - tw) / 2, b + h - pasek + (pasek - th) / 2);
	}
	delete gc;
	dc.SelectObject(wxNullBitmap);
	odb = bmp.ConvertToImage();
}

void Okno::DodajZdjecie(double t)
{
	const Zdjecie& zdj = zdjecia[numer % zdjecia.size()];
	numer++;

	// kolejne zdjecie trafia do kolejnego slotu
	int s = nastepnySlot;
	nastepnySlot = (s + 1) % cfg.sloty.size();
	const Slot& sl = cfg.sloty[s];

	Obiekt o;
	o.start = t;
	o.znika = false;
	o.startZnikania = 0;
	o.x = int(sl.x * W);
	o.y = int(sl.y * H);
	o.slot = s;

	wxImage odb = ZrobOdbitke(zdj.plik, int(sl.w * W), int(sl.h * H), zdj.podpis);
	if (!odb.IsOk()) return;
	o.obraz = odb.Rotate(sl.kat * 3.14159265358979323846 / 180.0, wxPoint(odb.GetWidth() / 2, odb.GetHeight() / 2), true);

	// stare zdjecie w tym slocie plynnie znika
	for (auto& st : obiekty)
		if (!st.znika && st.slot == o.slot)
		{
			st.znika = true;
			st.startZnikania = t;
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
		const double P = Konfiguracja::PRZEJSCIE;
		double alfa = std::min(1.0, std::max(0.0, (t - o.start) / P));
		if (o.znika) alfa *= std::max(0.0, 1 - (t - o.startZnikania) / P);
		Nakladaj(obraz, o.obraz, o.x, o.y, alfa);
	}
	klatka = wxBitmap(obraz);
	plotno->Refresh(false);
}

void Okno::OnTimer(wxTimerEvent& e)
{
	// Czas pokazu rosnie o czas, ktory minal od poprzedniej klatki, ale najwyzej o
	// MAKS_KROK. Gdy program na chwile stanie (wczytywanie duzego zdjecia, wolna
	// klatka), przejscie nie "przeskakuje" - jest kontynuowane od miejsca, w ktorym bylo.
	const double MAKS_KROK = 0.05;
	long teraz = zegar.Time();
	czas += std::min((teraz - poprzedniTick) / 1000.0, MAKS_KROK);
	poprzedniTick = teraz;
	double t = czas;

	if (t - ostatniaZmiana >= Konfiguracja::INTERWAL)
	{
		DodajZdjecie(t);
		ostatniaZmiana = t;
		// czas wczytywania nowego zdjecia nie jest wliczany do przejscia
		poprzedniTick = zegar.Time();
	}

	bool animacja = false;
	for (auto& o : obiekty)
		if (t - o.start < Konfiguracja::PRZEJSCIE + 0.1 || o.znika) animacja = true;

	obiekty.erase(std::remove_if(obiekty.begin(), obiekty.end(), [&](const Obiekt& o)
		{ return o.znika && t - o.startZnikania > Konfiguracja::PRZEJSCIE; }), obiekty.end());

	if (animacja) Rysuj(t);
}

void Okno::OnPaint(wxPaintEvent& e)
{
	wxAutoBufferedPaintDC dc(plotno);
	if (klatka.IsOk()) dc.DrawBitmap(klatka, 0, 0);
}

void Okno::OnKey(wxKeyEvent& e)
{
	if (e.GetKeyCode() == WXK_ESCAPE) Close();
	else e.Skip();
}