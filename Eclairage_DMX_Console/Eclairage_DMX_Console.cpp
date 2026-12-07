#include "PilotageLumiere.h"

int main() {
	DasHardDmx dmx;
    vector<PilotageLumiere> pilotage;

    int nb = 0;
    int equipement = 0;
    int r = 0;
    int g = 0;
    int b = 0;
    int w = 0;
    int choix = 0;
    int defil = 0;
    int nb_equipement = 0;
    unsigned char values[4];

    if (dmx.open() == 0) { 
        cout << "Il y a un probleme avec l overture du projet\n";
        return 1; 
    }

    cout << "Nb d'équipement\n";
    cin >> nb;

    for (int i = 0; i < nb; i++) {
        int modif = (i * 4) + 1;
        pilotage.push_back(PilotageLumiere(modif));
    }

    while (true){
        cout << "Voulais vous modifier un equipement (ecrire 0) ou plusieur equipements (ecrire 1)";
        cin >> choix;

        cout << "Voulais vous un defilement (0 = non, 1 = oui)\n";
        cin >> defil;
        cout << "\n";

        cout << "Donner le numero de l'équipement \n";
        cin >> equipement;
        cout << "\n";

        equipement--;

        if (choix == 0) {
            if (defil == 0) {
                cout << "Valeur de rouge\n";
                cin >> r;
                cout << "\n";

                cout << "Valeur de vert\n";
                cin >> g;
                cout << "\n";

                cout << "Valeur de bleu\n";
                cin >> b;
                cout << "\n";

                cout << "Valeur de blanc\n";
                cin >> w;
                cout << "\n";

                pilotage[equipement].setColor(r, g, b, w);

                dmx.setChannel(pilotage[equipement].getAddress(), pilotage[equipement].getR());
                dmx.setChannel(pilotage[equipement].getAddress() + 1, pilotage[equipement].getG());
                dmx.setChannel(pilotage[equipement].getAddress() + 2, pilotage[equipement].getB());
                dmx.setChannel(pilotage[equipement].getAddress() + 3, pilotage[equipement].getW());

                dmx.send();
            }
            
            if (defil == 1) {
                for (int j = 0; j < 4; j++) {
                    for (int i = 0; i < 100; i++) {
                        dmx.setChannel(pilotage[equipement].getAddress() + j, 255 * (i / 100));

                        dmx.send();

                        this_thread::sleep_for(chrono::milliseconds(20));
                    }
                }
            }
        }
        
        if (choix == 1) {
            cout << "Donner le nombre d'equipement a modifier\n";
            cin >> nb_equipement;

            if (defil == 0) {
                cout << "Valeur de rouge\n";
                cin >> r;
                cout << "\n";

                cout << "Valeur de vert\n";
                cin >> g;
                cout << "\n";

                cout << "Valeur de bleu\n";
                cin >> b;
                cout << "\n";

                cout << "Valeur de blanc\n";
                cin >> w;
                cout << "\n";

                if (int i = 0; i < nb_equipement) {
                    pilotage[equipement + i].setColor(r, g, b, w);
                }

                values[0] = pilotage[equipement].getR();
                values[1] = pilotage[equipement].getG();
                values[2] = pilotage[equipement].getB();
                values[3] = pilotage[equipement].getW();

                for (int i = 0; i < nb_equipement; i++) {
                    dmx.setChannels(pilotage[equipement + i].getAddress(), values, 4);
                }
                
                dmx.send();
            }
            
            if (defil == 1) {

                if (int i = 0; i < nb_equipement) {
                    pilotage[equipement + i].setColor(r, g, b, w);
                }

                for (int i = 0; i < 100; i++) {
                    for (int k = 0; k < 4; k++) {
                        values[k] = 255 * (i / 100);
                    }
                    
                    for (int j = 0; j < nb_equipement; j++) {
                        dmx.setChannels(pilotage[equipement + j].getAddress(), values, 4);
                    }

                    dmx.send();

                    this_thread::sleep_for(chrono::milliseconds(20));
                }
            }
        }
    }

    //dmx.blackout();
    dmx.close();
    
    return 0;
}