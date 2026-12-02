#pragma once

#include <chrono>
#include <iostream>
#include <thread>

#include "DasHardDmx.h"

#define MAX 512

using namespace std;

class PilotageLumiere {

	int address;

	int R;
	int G;
	int B;
	int W;

public:
	PilotageLumiere(int address, int R = 0, int G = 0, int B = 0, int W = 0);
	void setColor(int R = 0, int G = 0, int B = 0, int W = 0);
	int getAddress();
	void setAddress(int address);

	int getR() { return R; }
	int getG() { return G; }
	int getB() { return B; }
	int getW() { return W; }
};

