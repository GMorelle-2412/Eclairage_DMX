//*********************************************************************************************
//* Programme : PilotageLumiere.h                                             Date : 29/11/2026
//*--------------------------------------------------------------------------------------------
//* Dernière mise à jour : 10/12/2026
//*
//* Programmeurs : Geoffrey MORELLE                                              Classe : CIEL2
//*                Baptiste REMOND
//*--------------------------------------------------------------------------------------------
//* But : Déclare la classe PilotageLumiere, qui mémorise l'adresse DMX et la couleur d'un
//*       projecteur, et permet de les lire ou de les modifier.
//* Programmes associés : DasHardDmx.h
//*********************************************************************************************
#pragma once

#include <chrono>
#include <iostream>
#include <thread>

#include "DasHardDmx.h"

class PilotageLumiere {

	int address;

	int R;
	int G;
	int B;
	int W;

public:
	PilotageLumiere(int address, int R = 0, int G = 0, int B = 0, int W = 0);

	//Fonction set
	void setColor(int R = 0, int G = 0, int B = 0, int W = 0);
	void setAddress(int address);

	//Fonction get
	int getAddress();
	int getR();
	int getG();
	int getB();
	int getW();
};

