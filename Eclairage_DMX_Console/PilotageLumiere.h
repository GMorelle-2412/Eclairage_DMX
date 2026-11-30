#pragma once

#include <chrono>
#include <iostream>
#include <thread>

#include "DasHardDmx.h"

#define MAX 512

using namespace std;

class PilotageLumiere {

public: 
	PilotageLumiere();

	int charge_dmx(DasHardDmx &dmx);
	void ajout_dmx(int channel, int valeur, int addr, DasHardDmx& dmx);
	void vide(DasHardDmx& dmx);

	~PilotageLumiere();
};

