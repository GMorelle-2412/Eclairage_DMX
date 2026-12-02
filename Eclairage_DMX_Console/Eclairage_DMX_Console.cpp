#include "PilotageLumiere.h"

int main() {
	DasHardDmx dmx;
    std::vector<PilotageLumiere> pilotage;

    int nb = 0;
    int equipement = 0;
    int r = 0;
    int g = 0;
    int b = 0;
    int w = 0;
    int choix = 0;

    dmx.open();

    cout << "Nb d'équipement : \n";
    cin >> nb;

    for (int i = 0; i < nb; i++) {
        int modif = (i * 4) + 1;
        pilotage.push_back(PilotageLumiere(modif));
    }
    //pilotage.push_back(PilotageLumiere(1));
    //pilotage.push_back(PilotageLumiere(5));
    //pilotage.push_back(PilotageLumiere(9));

    while (true){
        

        cout << "Donner le numero de l'équipement \n";
        cin >> equipement;
        cout << "\n";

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

        equipement--;

        pilotage[equipement].setColor(r, g, b, w);
     
        //pilotage[0].setColor(255, 0, 0, 0);
        //pilotage[1].setColor(0, 255, 0, 0);
        //pilotage[2].setColor(0, 0, 255, 0);

        dmx.setChannel(pilotage[equipement].getAddress(), pilotage[equipement].getR());
        dmx.setChannel(pilotage[equipement].getAddress() + 1, pilotage[equipement].getG());
        dmx.setChannel(pilotage[equipement].getAddress() + 2, pilotage[equipement].getB());
        dmx.setChannel(pilotage[equipement].getAddress() + 3, pilotage[equipement].getW());

        /*for (int i = 0; i < pilotage.size(); i++)
        {
            dmx.setChannel(pilotage[i].getAddress(), pilotage[i].getR());
            dmx.setChannel(pilotage[i].getAddress() + 1, pilotage[i].getG());
            dmx.setChannel(pilotage[i].getAddress() + 2, pilotage[i].getB());
            dmx.setChannel(pilotage[i].getAddress() + 3, pilotage[i].getW());
        }*/

        dmx.send();
        std::this_thread::sleep_for(std::chrono::milliseconds(20));

        
    }

    dmx.blackout();
    dmx.close();
    
    return 0;
}