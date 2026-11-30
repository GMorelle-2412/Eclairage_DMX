#include "PilotageLumiere.h"
#include "Lumiere.h"

int main() {
    PilotageLumiere ctl;
	DasHardDmx dmx;

    dmx.open();

    std::vector<Lumiere> lumieres;

    lumieres.push_back(Lumiere(1));
    lumieres.push_back(Lumiere(5));
    lumieres.push_back(Lumiere(9));

    while (true)
    {
        lumieres[0].setColor(255, 0, 0, 0);
        lumieres[1].setColor(0, 255, 0, 0);
        lumieres[2].setColor(0, 0, 255, 0);

        for (int i = 0; i < lumieres.size(); i++)
        {
            dmx.setChannel(lumieres[i].getAddress(), lumieres[i].getR());
            dmx.setChannel(lumieres[i].getAddress() + 1, lumieres[i].getG());
            dmx.setChannel(lumieres[i].getAddress() + 2, lumieres[i].getB());
            dmx.setChannel(lumieres[i].getAddress() + 3, lumieres[i].getW());
        }

        dmx.send();
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }


    dmx.blackout();
    dmx.close();
    /*
    int channel = 0;
    int valeur = 0;
    int addr = 0;

    if (ctl.charge_dmx(dmx) == 1) return 1;

    while (true) {
        _fgetchar();
        cin.ignore();
        ctl.vide(dmx);

        cout << "Choisire l'adresse\n";
        cout << ">>> ";
        cin >> addr;
        cout << "\n";

        cout << "Choisire un channel\n";
        cout << ">>> ";
        cin >> channel;
        cout << "\n";

        cout << "Choisire une valeur en décimal (entre 0 et 255)\n";
        cout << ">>> ";
        cin >> valeur;
        if (valeur < 0 || valeur > 255) {
            cout << "la valeur en décimal est trop grande";
            continue;
        }
        cout << "\n";

        ctl.ajout_dmx(channel, valeur, addr, dmx);
    }
    */
    return 0;
}