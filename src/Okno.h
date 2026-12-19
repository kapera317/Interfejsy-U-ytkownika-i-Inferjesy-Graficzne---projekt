#pragma once
#include <wx/wx.h>
#include <vector>
#include "Konfiguracja.h"

struct Obiekt
{
	wxImage obraz;
	int x, y;
	int slot;
	double start;
	bool znika;
	double startZnikania;
};

class Okno : public wxFrame
{
public:
	Okno(const Konfiguracja& k);
	bool ok = false;

private:
	Konfiguracja cfg;
	std::vector<Zdjecie> zdjecia;
	size_t numer = 0;
	int nastepnySlot = 0;
	std::vector<Obiekt> obiekty;
	wxImage tloObraz;
	wxImage obrazRamki;
	wxPanel* plotno = nullptr;
	wxBitmap klatka;
	wxTimer timer;
	wxStopWatch zegar;
	long poprzedniTick = 0;      // odczyt zegara (ms) przy poprzednim wywolaniu OnTimer
	double czas = 0;             // czas pokazu (s) - z niego licza sie przejscia
	double ostatniaZmiana = 0;
	int W = 0, H = 0;

	void WczytajListe();
	void DodajZdjecie(double t);
	wxImage ZrobOdbitke(const wxString& plik, int maxW, int maxH, const wxString& podpis);
	void RysujPodpis(wxImage& odb, const wxString& podpis, int b, int w, int h, int dol);
	void Rysuj(double t);
	void Nakladaj(wxImage& cel, const wxImage& obraz, int cx, int cy, double alfa);

	void OnTimer(wxTimerEvent& e);
	void OnPaint(wxPaintEvent& e);
	void OnKey(wxKeyEvent& e);
};