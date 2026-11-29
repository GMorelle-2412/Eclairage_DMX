#include <iostream>
#include <vector>
#include "PilotageLumiere.h"

using namespace std;

int main(){
    PilotageLumiere ctl;
    vector<PilotageLumiere> lumieres;

    if (ctl.start() == 1) return 1;

    int nb_dmx = 0;
    int channel, rouge, vert, bleu, blanc = 0;
    int choix = 0;

    cout << "Nombre d'equipement DMX\n>>> ";
    cin >> nb_dmx;
    cout << "\n";
    
    int pd = 0;
    for (int i = 0; i < nb_dmx; i++) {
        pd = (i * 4) + 1;
        lumieres.push_back(PilotageLumiere(pd));
    }
    cout << "\n";

    while (true) {
        cout << "\nChoisire un channel\n>>> ";
        cin >> channel;
        cout << "\n";

        cout << "Choisire le niveau de rouge\n>>> ";
        cin >> rouge;
        cout << "\n";

        cout << "Choisire le niveau de vert\n>>> ";
        cin >> vert;
        cout << "\n";

        cout << "Choisire le niveau de bleu\n>>> ";
        cin >> bleu;
        cout << "\n";

        cout << "Choisire le niveau de blanc\n>>> ";
        cin >> blanc;
        cout << "\n";

        lumieres[channel].set_rgbw(rouge, vert, bleu, blanc);

        for (int i = 0; i < lumieres.size(); i++) {
            lumieres[i].sauve_channel(lumieres[i].address, lumieres[i].R);
            lumieres[i].sauve_channel(lumieres[i].address + 1, lumieres[i].G);
            lumieres[i].sauve_channel(lumieres[i].address + 2, lumieres[i].B);
            lumieres[i].sauve_channel(lumieres[i].address + 3, lumieres[i].W);
        }

        ctl.envoi();
    }

    return 0;
}
