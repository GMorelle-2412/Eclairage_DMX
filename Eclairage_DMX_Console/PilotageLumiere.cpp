#include "PilotageLumiere.h"

PilotageLumiere::PilotageLumiere(int addr, int R, int G, int B, int W){
	set_address(addr);
	set_rgbw(R, G, B, W);
}


int PilotageLumiere::start() {
	if (m_dll) return 0;
	m_dll = ::LoadLibraryW(L"DasHard2006.dll");

	if (!m_dll) {
		lastError = "LoadLibrary a echoue (code " + std::to_string(::GetLastError())
			+ "). Code 193 = projet compile en 64 bits : utiliser x86/Win32. "
			"Code 126 = DasHard2006.dll introuvable.";
		return 1;
	}
	com_dmx = reinterpret_cast<CommandFn>(::GetProcAddress(m_dll, "DasUsbCommand"));

	if (!com_dmx) {
		lastError = "Fonction DasUsbCommand introuvable dans la DLL";
		::FreeLibrary(m_dll);
		m_dll = nullptr;
		return 1;
	}

	if (!com_dmx) {
		cout << "Le fichier DLL n'est pas trouver\n";
		return 1;
	}
	else cout << "Le fichier DLL est trouver : DLL version " << t_version << "\n";

	if (!open) {
		cerr << "Erreur : " << lastError << "\n";
		return 1;
	}
	else cout << "Le boitier DMX est trouver\n";

	t_version = com_dmx(DHC_INIT, 0, nullptr);
	int v = com_dmx(DHC_OPEN, 0, nullptr);
	if (v != DHE_OK || v != DHE_ERROR_ALREADYOPEN) return 1;

	open = true;
	return 0;
}

int PilotageLumiere::sauve_channel(int channel, unsigned char value){
	tab_envoi[channel - 1] = value;

	return 0;
}

int PilotageLumiere::envoi(){
	com_dmx(DHC_DMXOUT, MAX, tab_envoi);

	return 0;
}

int PilotageLumiere::vanish(){
	for (int c = 1; c < MAX; c++) {
		tab_envoi[c - 1] = 0;
	}

	return 0;
}

int PilotageLumiere::end(){
	com_dmx(DHC_CLOSE, 0, nullptr);
	com_dmx(DHC_EXIT, 0, nullptr);

	return 0;
}


PilotageLumiere::~PilotageLumiere(){}