//*********************************************************************************************
//* Programme : PilotageLumiere.cpp											  Date : 29/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 10/12/2026
//*
//* Programmeurs : Geoffrey MORELLE                                              Classe : CIEL2
//*                Baptiste REMOND
//*--------------------------------------------------------------------------------------------
//* But : Mémorise l'adresse DMX et la couleur d'un projecteur, et permet de les lire ou de les
//		  modifier.
//* Programmes associés : PilotageLumiere.h
//*********************************************************************************************
#include "PilotageLumiere.h"

//---------------------------------------------------------------------------------------------
//* Constructeur PilotageLumiere : initialise l'adresse et la couleur d'un équipement
//* Paramètres :
//*  - int address : adresse DMX de l'équipement
//*  - int R : valeur de rouge
//*  - int G : valeur de vert
//*  - int B : valeur de bleu
//*  - int W : valeur de blanc
//*
//* Valeur de retour : aucune (constructeur).
//---------------------------------------------------------------------------------------------
PilotageLumiere::PilotageLumiere(int address, int R, int G, int B, int W){
	setAddress(address);
	setColor(R, G, B, W);
}

//Fonction set
//---------------------------------------------------------------------------------------------
//* Fonction setColor : modifie la couleur de l'équipement
//* Paramètres :
//*  - int R : valeur de rouge
//*  - int G : valeur de vert
//*  - int B : valeur de bleu
//*  - int W : valeur de blanc
//*
//* Valeur de retour : aucune (void).
//---------------------------------------------------------------------------------------------
void PilotageLumiere::setColor(int R, int G, int B, int W){
	this->R = R;
	this->G = G;
	this->B = B;
	this->W = W;
}

//---------------------------------------------------------------------------------------------
//* Fonction setAddress : modifie l'adresse DMX de l'équipement
//* Paramètres :
//*  - int address : nouvelle adresse DMX
//*
//* Valeur de retour : aucune (void).
//---------------------------------------------------------------------------------------------
void PilotageLumiere::setAddress(int address) { this->address = address; }


//Fonction get
//---------------------------------------------------------------------------------------------
//* Fonction getAddress : renvoie l'adresse DMX de l'équipement
//* Paramètres : aucun
//*
//* Valeur de retour : int, l'adresse DMX.
//---------------------------------------------------------------------------------------------
int PilotageLumiere::getAddress() { return address; }

//---------------------------------------------------------------------------------------------
//* Fonction getR : renvoie la valeur de rouge de l'équipement
//* Paramètres : aucun
//*
//* Valeur de retour : int, la valeur de rouge.
//---------------------------------------------------------------------------------------------
int PilotageLumiere::getR() { return R; }

//---------------------------------------------------------------------------------------------
//* Fonction getG : renvoie la valeur de vert de l'équipement
//* Paramètres : aucun
//*
//* Valeur de retour : int, la valeur de vert.
//---------------------------------------------------------------------------------------------
int PilotageLumiere::getG() { return G; }

//---------------------------------------------------------------------------------------------
//* Fonction getB : renvoie la valeur de bleu de l'équipement
//* Paramètres : aucun
//*
//* Valeur de retour : int, la valeur de bleu.
//---------------------------------------------------------------------------------------------
int PilotageLumiere::getB() { return B; }

//---------------------------------------------------------------------------------------------
//* Fonction getW : renvoie la valeur de blanc de l'équipement
//* Paramètres : aucun
//*
//* Valeur de retour : int, la valeur de blanc.
//---------------------------------------------------------------------------------------------
int PilotageLumiere::getW() { return W; }