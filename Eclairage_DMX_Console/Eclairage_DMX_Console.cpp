#include "PilotageLumiere.h"
#include <cstdlib>

using namespace std;

//Fonctions set
void setDefilement(int& autorisation) {
    cout << "Voulais vous un defilement (0 = non, 1 = oui)\n";
    cin >> autorisation;
    cout << "\n";
}

void setNbEquipement(int& equipement) {
    cout << "Donner le numero de l'équipement\n";
    cin >> equipement;
    cout << "\n";

    equipement--;
}

void preSetColor(int& r, int& g, int& b, int& w) {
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
}


//Fonction get
void getDefilement(int autorisation, char *tab) {
    if (autorisation == 0) {
        tab[0] = 'n';
        tab[1] = 'o';
        tab[2] = 'n';
        tab[3] = '\0';
    }
    
    if (autorisation == 1) {
        tab[0] = 'o';
        tab[1] = 'u';
        tab[2] = 'i';
        tab[3] = '\0';
    }
}


//Fonctions injection
void equipementUnique(int autorisation, int r, int g, int b, int w, DasHardDmx& dmx, vector<PilotageLumiere> pilotage, int &equipement) {
    //pas de defilement
    if (autorisation == 0) {
        setNbEquipement(equipement);
        preSetColor(r, g, b, w);

        pilotage[equipement].setColor(r, g, b, w);

        dmx.setChannel(pilotage[equipement].getAddress(), pilotage[equipement].getR());
        dmx.setChannel(pilotage[equipement].getAddress() + 1, pilotage[equipement].getG());
        dmx.setChannel(pilotage[equipement].getAddress() + 2, pilotage[equipement].getB());
        dmx.setChannel(pilotage[equipement].getAddress() + 3, pilotage[equipement].getW());

        dmx.send();
    }

    //defilement
    if (autorisation == 1) {
        for (int j = 0; j < 4; j++) {
            for (int i = 0; i < 100; i++) {
                dmx.setChannel(pilotage[equipement].getAddress() + j, 255 * (i / 100.0));

                dmx.send();

                this_thread::sleep_for(chrono::milliseconds(20));
            }
        }
    }
}

void equipementMultible(int autorisation, int r, int g, int b, int w, DasHardDmx& dmx, vector<PilotageLumiere> pilotage, int &equipement, int& nb_equipement, unsigned char* values) {
    
    cout << "Donner le premier equipement a modifier\n";
    cin >> equipement;
    cout << "\n";
    
    equipement--;

    cout << "Donner le nombre d'equipement a modifier\n";
    cin >> nb_equipement;
    cout << "\n";

    //pas de defilement
    if (autorisation == 0) {
        preSetColor(r, g, b, w);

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

    //defilement
    if (autorisation == 1) {
        preSetColor(r, g, b, w);

        values[0] = r;
        values[1] = g;
        values[2] = b;
        values[3] = w;

        int sauve[4]{ r, g, b, w };

        for (int i = 0; i < 4; i++) {

            values[i] = sauve[i];

            for (int k = 0; k < 63; k++) {
                if (values[i] + 1 < 63 * 4) values[i] += 4;
                else values[i] = 0;

                //sauve channels
                for (int j = equipement; j < nb_equipement + equipement; j++) dmx.setChannels(pilotage[j].getAddress(), values, 4);

                dmx.send();

                //this_thread::sleep_for(chrono::milliseconds(200));
            }
        }
    }
}


//Fonction de modification console
void modifChoix(int& choix, int autorisation) {
    char getdefil[4];
    getDefilement(autorisation, getdefil);
    
    cout << "-----------------------------------------------------\n";

    cout << "Injection :\n";
    cout << "Modifier un equipement (0)\n";
    cout << "Modifier plusieur equipements (1)\n\n";

    cout << "Option :\n";
    cout << "Modifier le defilement (2) | etat : " << getdefil << "\n";

    cout << "\n>>> ";
    cin >> choix;
    cout << "\n";
}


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
    unsigned char values[4];
    
    //Verification DLL + USB
    if (dmx.open() == 0) { 
        cout << "Il y a un probleme avec l overture du projet\n";
        return 1; 
    }

    //Init
    cout << "Nb d'équipement total\n";
    cin >> nb;
    cout << "\n";

    system("CLS");

    for (int i = 0; i < nb; i++) {
        int modif = (i * 4) + 1;
        pilotage.push_back(PilotageLumiere(modif));
    }

    while (true){
        modifChoix(choix, defil);

        if (choix == 0) equipementUnique(defil, r, g, b, w, dmx, pilotage, equipement);
        if (choix == 1) equipementMultible(defil, r, g, b, w, dmx, pilotage, equipement, nb, values);
        if (choix == 2) setDefilement(defil);

        system("CLS");
    }

    dmx.close();
    
    return 0;
}