#pragma once
#include <vector>
#include <wx/string.h>
#include <wx/arrstr.h>
#include <wx/colour.h>

struct Slot
{
	double x, y, w, h, kat;
};

struct Konfiguracja
{
	std::vector<Slot> sloty;         
	wxString tlo;                   
	bool ramka = true;             
	wxString typRamki = "polaroid";  
	wxColour kolorRamki = wxColour(255, 255, 255); 
	std::vector<wxString> kolejnosc; 

	
	static constexpr double INTERWAL = 2.5;     
	static constexpr double PRZEJSCIE = 1.0;   
	static constexpr int SZER_POLAROID = 15;    
	static constexpr int SZER_OZDOBNA = 40;     
	static const wxString KATALOG;               
	static const wxString PLIK_RAMKI;          
	static const wxColour KOLOR_TLA;            

	wxArrayString bledy;             

	bool Wczytaj(const wxString& nazwa);
};
