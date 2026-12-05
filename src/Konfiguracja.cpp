#include "Konfiguracja.h"
#include <wx/textfile.h>
#include <wx/tokenzr.h>
#include <wx/filefn.h>

static wxColour CzytajKolor(const wxString& s)
{
	long r = 0, g = 0, b = 0;
	wxStringTokenizer t(s, " ");
	t.GetNextToken().ToLong(&r);
	t.GetNextToken().ToLong(&g);
	t.GetNextToken().ToLong(&b);
	return wxColour(r, g, b);
}

bool Konfiguracja::Wczytaj(const wxString& nazwa)
{
	wxTextFile plik;
	bool jest = wxFileExists(nazwa) && plik.Open(nazwa, wxConvUTF8);

	for (size_t i = 0; jest && i < plik.GetLineCount(); i++)
	{
		wxString linia = plik.GetLine(i).Trim().Trim(false);
		if (linia.empty() || linia[0] == '#') continue;

		wxString klucz = linia.BeforeFirst('=').Trim();
		wxString wartosc = linia.AfterFirst('=').Trim(false);

		if (klucz == "interwal") wartosc.ToCDouble(&interwal);
		else if (klucz == "przejscie") wartosc.ToCDouble(&przejscie);
		else if (klucz == "tryb") tryb = wartosc;
		else if (klucz == "katalog") katalog = wartosc;
		else if (klucz == "tlo") tlo = wartosc;
		else if (klucz == "kolor_tla") kolorTla = CzytajKolor(wartosc);
		else if (klucz == "ramka") ramka = wartosc;
		else if (klucz == "kolor_ramki") kolorRamki = CzytajKolor(wartosc);
		else if (klucz == "plik_ramki") plikRamki = wartosc;
		else if (klucz == "szerokosc_ramki") { long v; if (wartosc.ToLong(&v)) szerokoscRamki = v; }
		else if (klucz == "maks_zdjec") { long v; if (wartosc.ToLong(&v)) maksZdjec = v; }
		else if (klucz == "monitor") { long v; if (wartosc.ToLong(&v)) monitor = v; }
		else if (klucz == "slot")
		{
			Slot s = { 0.5, 0.5, 0.3, 0.3, 0 };
			wxStringTokenizer t(wartosc, " ");
			t.GetNextToken().ToCDouble(&s.x);
			t.GetNextToken().ToCDouble(&s.y);
			t.GetNextToken().ToCDouble(&s.w);
			t.GetNextToken().ToCDouble(&s.h);
			t.GetNextToken().ToCDouble(&s.kat);
			sloty.push_back(s);
		}
		else if (klucz == "zdjecie")
		{
			Pozycja p;
			p.plik = wartosc.BeforeFirst(';').Trim();
			wxString reszta = wartosc.AfterFirst(';');
			long nr = 0;
			reszta.BeforeFirst(';').Trim().Trim(false).ToLong(&nr);
			p.slot = nr - 1;
			p.podpis = reszta.AfterFirst(';').Trim().Trim(false);
			lista.push_back(p);
		}
	}

	if (sloty.empty())
	{
		sloty.push_back({ 0.25, 0.3, 0.35, 0.45, -5 });
		sloty.push_back({ 0.72, 0.3, 0.35, 0.45, 4 });
		sloty.push_back({ 0.30, 0.75, 0.35, 0.45, 3 });
		sloty.push_back({ 0.70, 0.75, 0.35, 0.45, -4 });
	}
	return jest;
}
