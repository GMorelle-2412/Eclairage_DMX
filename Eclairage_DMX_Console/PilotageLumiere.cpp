#include "PilotageLumiere.h"

PilotageLumiere::PilotageLumiere() {}


int PilotageLumiere::charge_dmx(DasHardDmx &dmx) {
    if (!dmx.isLoaded()) {
        cout << "Le fichier DLL n'est pas trouver\n";
        return 1;
    }
    else cout << "Le fichier DLL est trouver : DLL version " << dmx.version() << "\n";
    
    if (!dmx.open()) {
        std::cerr << "Erreur : " << dmx.lastError() << "\n";
        return 1;
    }
    else cout << "Le boitier DMX est trouver\n";

    return 0;
}

void PilotageLumiere::ajout_dmx(int channel, int valeur, int addr, DasHardDmx& dmx) {
    //Re:Zero
    for (int c = 1; c < MAX; c++) {
        dmx.m_block[c - 1] = 0;
    }
    dmx.m_cmd(DHC_DMXOUT, MAX, dmx.m_block);
    
    //AZ
    /*int svp = (4 * (addr - 1));
    for (int c = 0; c < svp && c != MAX - 1; c++) {
        dmx.m_block[c] = 0;
    }*/

    /*int svp2 = svp + channel - 1;
    cout << "bits = " << svp << "\n";
    cout << "channel = " << svp2 << "\n";*/
    //int t = (4 * (addr - 1) + channel - 1);
    dmx.m_block[3] = valeur;

    //for (int i = 0; i < 50; i++)cout << "m_block = " << dmx.m_block[i];

    dmx.m_cmd(DHC_DMXOUT, MAX, dmx.m_block);
}

void PilotageLumiere::vide(DasHardDmx& dmx) {
    
}


PilotageLumiere::~PilotageLumiere(){}