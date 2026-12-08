#include "PilotageLumiere.h"

using namespace std;

//Fonctions set
int setDefilement(int& autorisation) {
    cout << "Voulais vous un defilement (0 = non, 1 = oui)\n";
    cin >> autorisation;
    cout << "\n";

    if (autorisation == 0 || autorisation == 1) return 0;
 
    autorisation = 0;
    return 1;
}

int setNbEquipement(int& equipement) {
    cout << "Donner le numero de l'équipement cible\n";
    cin >> equipement;
    cout << "\n";

    if (equipement < 1) return 1;

    equipement--;

    return 0;
}

int preSetColor(int& r, int& g, int& b, int& w) {
    cout << "Valeur de rouge\n";
    cin >> r;
    cout << "\n";
    if (r < 0 || r > 255) return 1;

    cout << "Valeur de vert\n";
    cin >> g;
    cout << "\n";
    if (g < 0 || g > 255) return 1;

    cout << "Valeur de bleu\n";
    cin >> b;
    cout << "\n";
    if (b < 0 || b > 255) return 1;

    cout << "Valeur de blanc\n";
    cin >> w;
    cout << "\n";
    if (w < 0 || w > 255) return 1;
    
    return 0;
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
int equipementUnique(int autorisation, int r, int g, int b, int w, DasHardDmx& dmx, vector<PilotageLumiere> pilotage, int& equipement) {
    if (setNbEquipement(equipement) == 1) {
        return 1;
    }

    if (preSetColor(r, g, b, w) == 1) {
        return 1;
    }

    //pas de defilement
    if (autorisation == 0) {
        pilotage[equipement].setColor(r, g, b, w);

        dmx.setChannel(pilotage[equipement].getAddress(), pilotage[equipement].getR());
        dmx.setChannel(pilotage[equipement].getAddress() + 1, pilotage[equipement].getG());
        dmx.setChannel(pilotage[equipement].getAddress() + 2, pilotage[equipement].getB());
        dmx.setChannel(pilotage[equipement].getAddress() + 3, pilotage[equipement].getW());

        dmx.send();
    }

    //defilement
    if (autorisation == 1) {
        pilotage[equipement].setColor(r, g, b, w);

        int tab[4];

        tab[0] = pilotage[equipement].getR();
        tab[1] = pilotage[equipement].getG();
        tab[2] = pilotage[equipement].getB();
        tab[3] = pilotage[equipement].getW();
          
        int sauve[4]{ tab[0], tab[1], tab[2], tab[3] };

        for(int i = 0; i < 4; i++) {
            tab[i] = sauve[i];


            for (int j = 0; j < 63; j++) {
                if (tab[i] + 1 < 63 * 4) tab[i] += 4; else tab[i] = 0;
           
                for (int k = 0; k < 4; k++) dmx.setChannel(pilotage[equipement].getAddress() + k, tab[k]);

                dmx.send(); 
            }
        }   
    }

    return 0;
}

int equipementMultible(int autorisation, int r, int g, int b, int w, DasHardDmx& dmx, vector<PilotageLumiere> pilotage, int &equipement, int& nb_equipement) {
    
    if (setNbEquipement(equipement) == 1) {
        return 1;
    }

    cout << "Donner le nombre d'equipement a modifier\n";
    cin >> nb_equipement;
    cout << "\n";

    if (preSetColor(r, g, b, w) == 1) {
        return 1;
    }

    //pas de defilement
    if (autorisation == 0) {
        if (int i = 0; i < nb_equipement) {
            pilotage[equipement + i].setColor(r, g, b, w);
        }

        unsigned char tab[4];

        tab[0] = pilotage[equipement].getR();
        tab[1] = pilotage[equipement].getG();
        tab[2] = pilotage[equipement].getB();
        tab[3] = pilotage[equipement].getW();

        for (int i = 0; i < nb_equipement; i++) {
            dmx.setChannels(pilotage[equipement + i].getAddress(), tab, 4);
        }

        dmx.send();
    }

    //defilement
    if (autorisation == 1) {
        if (int i = 0; i < nb_equipement) {
            pilotage[equipement + i].setColor(r, g, b, w);
        }

        unsigned char tab[4];

        tab[0] = pilotage[equipement].getR();
        tab[1] = pilotage[equipement].getG();
        tab[2] = pilotage[equipement].getB();
        tab[3] = pilotage[equipement].getW();

        int sauve[4]{ tab[0], tab[1], tab[2], tab[3] };

        for (int i = 0; i < 4; i++) {

            tab[i] = sauve[i];

            for (int k = 0; k < 63; k++) {
                if (tab[i] + 1 < 63 * 4) tab[i] += 4; else tab[i] = 0;

                for (int j = equipement; j < nb_equipement + equipement; j++) dmx.setChannels(pilotage[j].getAddress(), tab, 4);

                dmx.send();
            }
        }
    }

    return 0;
}

//Fonction de modification console
int init(int nb, vector<PilotageLumiere>& pilotage) {
    cout << "Nb d'équipement total\n";
    cout << ">>> ";
    cin >> nb;
    cout << "\n";

    system("CLS");

    if (nb == 0) return 1;

    for (int i = 0; i < nb; i++) {
        int modif = (i * 4) + 1;
        pilotage.push_back(PilotageLumiere(modif));
    }

    return 0;
}

void modifChoix(int& choix, int autorisation) {
    char getdefil[4];
    getDefilement(autorisation, getdefil);
    
    cout << "-----------------------------------------------------\n";

    cout << "Injection controler:\n";
    cout << "Modifier un equipement (0)\n";
    cout << "Modifier plusieur equipements (1)\n\n";

    cout << "Mode :\n";
    cout << "Defilement (2) | etat : " << getdefil << "\n";
    cout << "All black (3)\n";

    cout << "\n>>> ";
    cin >> choix;
    cout << "\n";
}


int main() {
	DasHardDmx dmx;
    vector<PilotageLumiere> pilotage;

    int r = 0;
    int g = 0;
    int b = 0;
    int w = 0;
    int nb = 0;
    int choix = 0;
    int defil = 0;
    int equipement = 0;
    
    //Verification DLL + USB
    if (dmx.open() == 0) { 
        cout << "Il y a un probleme avec l overture du projet\n";
        return 1; 
    }

    //Init
    int verifInit = init(nb, pilotage);
    if (verifInit == 1) {
        cout << "Il est imposible d'avoir 0 d'équipement\n";
        
        while (verifInit == 1){
            verifInit = init(nb, pilotage);
        }
    }
    
    while (true){
        modifChoix(choix, defil);

        if (choix == 0) equipementUnique(defil, r, g, b, w, dmx, pilotage, equipement);
        if (choix == 1) equipementMultible(defil, r, g, b, w, dmx, pilotage, equipement, nb);
        if (choix == 2) setDefilement(defil);
        if (choix == 3) dmx.blackout();

        system("CLS");
    }

    dmx.close();
    
    return 0;
}