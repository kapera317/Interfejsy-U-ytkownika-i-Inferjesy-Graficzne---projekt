#pragma once
#include <vector>
#include <wx/string.h>
#include <wx/arrstr.h>
#include <wx/colour.h>

// miejsce na zdjecie: srodek (x, y) i rozmiar (w, h) jako ulamki ekranu, kat w stopniach
struct Slot
{
	double x, y, w, h, kat;
};

struct Konfiguracja
{
	// --- opcje z pliku .cfg ---
	std::vector<Slot> sloty;          // slot = x y szer wys kat
	wxString tlo;                     // tlo = plik (puste = jednolity kolor)
	bool ramka = true;                // ramka = tak / nie
	wxString typRamki = "polaroid";   // typ_ramki = polaroid / ozdobna
	wxColour kolorRamki = wxColour(255, 255, 255);  // kolor_ramki = red / green / blue / black / white
	std::vector<wxString> kolejnosc;  // zdjecie = plik (kolejne linie = kolejnosc pokazu)

	// --- stale, nie da sie ich zmienic w pliku .cfg ---
	static constexpr double INTERWAL = 2.5;      // co ile sekund zmienia sie zdjecie
	static constexpr double PRZEJSCIE = 1.0;     // dlugosc plynnego przejscia (s)
	static constexpr int SZER_POLAROID = 15;     // szerokosc ramki polaroid (dol x4)
	static constexpr int SZER_OZDOBNA = 40;      // szerokosc ramki ozdobnej
	static const wxString KATALOG;               // folder ze zdjeciami
	static const wxString PLIK_RAMKI;            // obraz ramki ozdobnej
	static const wxColour KOLOR_TLA;             // kolor tla, gdy nie ma pliku tla

	wxArrayString bledy;              // problemy znalezione przy wczytywaniu

	bool Wczytaj(const wxString& nazwa);
};
