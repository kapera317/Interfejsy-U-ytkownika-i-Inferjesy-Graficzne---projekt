#include <wx/wx.h>
#include "Konfiguracja.h"
#include "Okno.h"

class MyApp : public wxApp
{
public:
	virtual bool OnInit();
};

IMPLEMENT_APP(MyApp);

bool MyApp::OnInit()
{
#ifdef __WXMSW__
	SetProcessDPIAware();
#endif
	wxInitAllImageHandlers();
	Konfiguracja cfg;
	wxString plik = argc > 1 ? wxString(argv[1]) : wxString("pokaz.cfg");
	if (!cfg.Wczytaj(plik))
		wxMessageBox("Nie znaleziono pliku " + plik + " - uzywam ustawien domyslnych.");
	Okno* okno = new Okno(cfg);
	if (!okno->ok)
	{
		okno->Destroy();
		return false;
	}
	return true;
}
