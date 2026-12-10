//*********************************************************************************************
//* Programme : Eclairage_DMX_Console.cpp                                     Date : 29/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 10/12/2026
//*
//* Programmeurs : Geoffrey MORELLE                                              Classe : CIEL2
//*                Baptiste REMOND
//*--------------------------------------------------------------------------------------------
//* But : Pouvoir interagir avec toutes les fonctionnalités demandées pour le contrôle de 
//        l'éclairage DMX.
//* Programmes associés : PilotageLumiere.h
//*********************************************************************************************

#include "PilotageLumiere.h"

using namespace std;

//Fonctions set
//---------------------------------------------------------------------------------------------
//* Fonction setDefilement : demande à l'utilisateur s'il veut activer le défilement
//* Paramètres :
//*  - int& autorisation : reçoit le choix saisi (0 = non, 1 = oui), remis à 0 si la saisie
//*    est différente de 0 et de 1
//*
//* Valeur de retour : int, 0 si la saisie est valide, 1 sinon.
//---------------------------------------------------------------------------------------------
int setDefilement(int& autorisation) {
    cout << "Voulais vous un defilement (0 = non, 1 = oui)\n";
    cin >> autorisation;
    cout << "\n";

    if (autorisation == 0 || autorisation == 1) return 0;
 
    autorisation = 0;
    return 1;
}

//---------------------------------------------------------------------------------------------
//* Fonction setNbEquipement : demande le numéro de l'équipement cible
//* Paramètres :
//*  - int& equipement : reçoit le numéro saisi, converti en indice (numéro - 1) s'il est
//*    supérieur ou égal à 1
//*
//* Valeur de retour : int, 0 si le numéro est supérieur ou égal à 1, 1 sinon.
//---------------------------------------------------------------------------------------------
int setNbEquipement(int& equipement) {
    cout << "Donner le numero de l'équipement cible\n";
    cin >> equipement;
    cout << "\n";

    if (equipement < 1) return 1;

    equipement--;

    return 0;
}

//---------------------------------------------------------------------------------------------
//* Fonction preSetColor : demande les valeurs de rouge, vert, bleu et blanc (0 à 255)
//* Paramètres :
//*  - int& r : reçoit la valeur de rouge
//*  - int& g : reçoit la valeur de vert
//*  - int& b : reçoit la valeur de bleu
//*  - int& w : reçoit la valeur de blanc
//*
//* Valeur de retour : int, 0 si les quatre valeurs sont valides, 1 dès qu'une valeur est
//* hors de l'intervalle 0 à 255 (les suivantes ne sont alors pas demandées).
//---------------------------------------------------------------------------------------------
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
//-------------------------------------------------------------------------------------------- -
//* Fonction getDefilement : convertit l'état du défilement en texte ("oui" ou "non")
//* Paramètres :
//*  - int autorisation : état du défilement (0 = non, 1 = oui)
//*  - char* tab : tableau d'au moins 4 caractères qui reçoit le texte
//*
//* Valeur de retour : aucune (void).
//---------------------------------------------------------------------------------------------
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
//---------------------------------------------------------------------------------------------
//* Fonction equipementUnique : modifie la couleur d'un seul équipement, avec ou sans
//* défilement
//* Paramètres :
//*  - int autorisation : état du défilement (0 = non, 1 = oui)
//*  - int r, int g, int b, int w : copies des couleurs, remplacées par la saisie
//*  - DasHardDmx& dmx : interface DMX utilisée pour envoyer les valeurs
//*  - vector<PilotageLumiere> pilotage : copie de la liste des équipements
//*  - int& equipement : reçoit l'indice de l'équipement cible
//*
//* Valeur de retour : int, 1 si le numéro d'équipement ou une couleur est invalide,
//* 0 sinon.
//---------------------------------------------------------------------------------------------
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

//---------------------------------------------------------------------------------------------
//* Fonction equipementMultible : modifie la couleur de plusieurs équipements consécutifs,
//* avec ou sans défilement
//* Paramètres :
//*  - int autorisation : état du défilement (0 = non, 1 = oui)
//*  - int r, int g, int b, int w : copies des couleurs, remplacées par la saisie
//*  - DasHardDmx& dmx : interface DMX utilisée pour envoyer les valeurs
//*  - vector<PilotageLumiere> pilotage : copie de la liste des équipements
//*  - int& equipement : reçoit l'indice du premier équipement cible
//*  - int& nb_equipement : reçoit le nombre d'équipements à modifier
//*
//* Valeur de retour : int, 1 si le numéro du premier équipement ou une couleur est
//* invalide, 0 sinon.
//---------------------------------------------------------------------------------------------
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
//---------------------------------------------------------------------------------------------
//* Fonction init : demande le nombre total d'équipements et crée la liste avec leurs
//* adresses DMX (1, 5, 9, ...)
//* Paramètres :
//*  - int nb : copie du nombre total d'équipements, remplacée par la saisie
//*  - vector<PilotageLumiere>& pilotage : liste à remplir
//*
//* Valeur de retour : int, 1 si le nombre saisi est 0, 0 sinon.
//---------------------------------------------------------------------------------------------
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

//---------------------------------------------------------------------------------------------
//* Fonction modifChoix : affiche le menu principal et lit le choix de l'utilisateur
//* Paramètres :
//*  - int& choix : reçoit le choix saisi
//*  - int autorisation : état du défilement, affiché dans le menu
//*
//* Valeur de retour : aucune (void).
//---------------------------------------------------------------------------------------------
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

//---------------------------------------------------------------------------------------------
//* Fonction main : ouvre l'interface DMX, initialise les équipements puis exécute en boucle
//* les actions choisies dans le menu
//* Paramètres : aucun
//*
//* Valeur de retour : int, 1 si l'ouverture de l'interface DMX échoue, 0 en fin de
//* programme (jamais atteint à cause de la boucle infinie).
//---------------------------------------------------------------------------------------------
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