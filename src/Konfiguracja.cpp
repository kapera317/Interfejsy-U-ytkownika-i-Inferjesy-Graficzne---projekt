#include "Konfiguracja.h"
#include <wx/textfile.h>
#include <wx/tokenzr.h>
#include <wx/filefn.h>
#include <algorithm>
#include <climits>

const wxString Konfiguracja::KATALOG = "zdjecia";
const wxString Konfiguracja::PLIK_RAMKI = "zasoby/ramka_ozdobna.png";
const wxColour Konfiguracja::KOLOR_TLA = wxColour(40, 35, 30);

static bool CzytajKolor(wxString s, wxColour& kolor)
{
	s.MakeLower();
	if (s == "red") kolor = wxColour(220, 30, 30);
	else if (s == "green") kolor = wxColour(30, 160, 60);
	else if (s == "blue") kolor = wxColour(30, 70, 200);
	else if (s == "black") kolor = wxColour(20, 20, 20);
	else if (s == "white") kolor = wxColour(255, 255, 255);
	else return false;
	return true;
}

bool Konfiguracja::Wczytaj(const wxString& nazwa)
{
	wxTextFile plik;
	bool jest = wxFileExists(nazwa) && plik.Open(nazwa, wxConvUTF8);

	for (size_t i = 0; jest && i < plik.GetLineCount(); i++)
	{
		wxString linia = plik.GetLine(i).Trim().Trim(false);
		if (linia.empty() || linia[0] == '#') continue;

		wxString nrLinii = wxString::Format("linia %d: ", (int)(i + 1));
		if (!linia.Contains("="))
		{
			bledy.Add(nrLinii + "brak znaku = (" + linia + ")");
			continue;
		}
		wxString klucz = linia.BeforeFirst('=').Trim().Lower();
		wxString wartosc = linia.AfterFirst('=').Trim().Trim(false);

		if (klucz == "slot")
		{
			// x y sa wymagane, szerokosc / wysokosc / kat moga zostac pominiete
			Slot s = { 0.5, 0.5, SLOT_SZER, SLOT_WYS, SLOT_KAT };
			double* pola[5] = { &s.x, &s.y, &s.w, &s.h, &s.kat };
			wxStringTokenizer t(wartosc, " \t");
			size_t ile = t.CountTokens();
			bool dobrze = ile >= 2 && ile <= 5;
			for (size_t k = 0; dobrze && k < ile; k++)
				dobrze = t.GetNextToken().ToCDouble(pola[k]);
			dobrze = dobrze && s.w > 0 && s.h > 0;
			if (dobrze) sloty.push_back(s);
			else bledy.Add(nrLinii + "slot wymaga od 2 do 5 liczb: x y [szer] [wys] [kat] (" + wartosc + ")");
		}
		else if (klucz == "tlo") tlo = wartosc;
		else if (klucz == "ramka")
		{
			wxString w = wartosc.Lower();
			if (w == "tak") ramka = true;
			else if (w == "nie") ramka = false;
			else bledy.Add(nrLinii + "ramka = tak albo nie (" + wartosc + ")");
		}
		else if (klucz == "typ_ramki")
		{
			wxString w = wartosc.Lower();
			if (w == "polaroid" || w == "ozdobna") typRamki = w;
			else bledy.Add(nrLinii + "typ_ramki = polaroid albo ozdobna (" + wartosc + ")");
		}
		else if (klucz == "kolor_ramki")
		{
			if (!CzytajKolor(wartosc, kolorRamki))
				bledy.Add(nrLinii + "kolor_ramki = red, green, blue, black albo white (" + wartosc + ")");
		}
		else if (klucz == "zdjecie")
		{
			// zdjecie = plik ; numer ; podpis   (numer i podpis mozna pominac)
			Zdjecie z;
			z.plik = wartosc.BeforeFirst(';').Trim();
			wxString reszta = wartosc.AfterFirst(';');
			wxString nr = reszta.BeforeFirst(';').Trim().Trim(false);
			z.podpis = reszta.AfterFirst(';').Trim().Trim(false);
			if (z.plik.empty())
				bledy.Add(nrLinii + "brak nazwy pliku zdjecia");
			else if (!nr.empty() && (!nr.ToLong(&z.kolejnosc) || z.kolejnosc < 1))
				bledy.Add(nrLinii + "numer kolejnosci musi byc liczba od 1 (" + nr + ")");
			else
				kolejnosc.push_back(z);
		}
		else bledy.Add(nrLinii + "nieznana opcja \"" + klucz + "\"");
	}

	// zdjecia z numerem rosnaco, zdjecia bez numeru na koncu (w kolejnosci linii)
	std::stable_sort(kolejnosc.begin(), kolejnosc.end(), [](const Zdjecie& a, const Zdjecie& b)
		{
			long ka = a.kolejnosc > 0 ? a.kolejnosc : LONG_MAX;
			long kb = b.kolejnosc > 0 ? b.kolejnosc : LONG_MAX;
			return ka < kb;
		});

	if (sloty.empty())
	{
		sloty.push_back({ 0.25, 0.3, 0.35, 0.45, -5 });
		sloty.push_back({ 0.72, 0.3, 0.35, 0.45, 4 });
		sloty.push_back({ 0.30, 0.75, 0.35, 0.45, 3 });
		sloty.push_back({ 0.70, 0.75, 0.35, 0.45, -4 });
	}
	return jest;
}
