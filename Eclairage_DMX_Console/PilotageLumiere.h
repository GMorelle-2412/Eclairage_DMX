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

