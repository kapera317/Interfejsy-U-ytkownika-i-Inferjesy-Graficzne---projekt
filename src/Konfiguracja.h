#pragma once
#include <vector>
#include <wx/string.h>
#include <wx/colour.h>

struct Slot
{
	double x, y, w, h, kat;
};

struct Pozycja
{
	wxString plik;
	int slot;
	wxString podpis;
};

struct Konfiguracja
{
	double interwal = 3.0;
	double przejscie = 1.0;
	wxString tryb = "sloty";
	wxString katalog;
	wxString tlo;
	wxColour kolorTla = wxColour(40, 40, 40);
	wxString ramka = "polaroid";
	wxColour kolorRamki = wxColour(250, 250, 250);
	wxString plikRamki;
	int szerokoscRamki = 15;
	int maksZdjec = 8;
	int monitor = 0;
	std::vector<Slot> sloty;
	std::vector<Pozycja> lista;

	bool Wczytaj(const wxString& nazwa);
};
