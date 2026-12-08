#include "PilotageLumiere.h"

PilotageLumiere::PilotageLumiere(int address, int R, int G, int B, int W){
	setAddress(address);
	setColor(R, G, B, W);
}


//Fonction set
void PilotageLumiere::setColor(int R, int G, int B, int W){
	this->R = R;
	this->G = G;
	this->B = B;
	this->W = W;
}

void PilotageLumiere::setAddress(int address) { this->address = address; }


//Fonction get
int PilotageLumiere::getAddress() { return address; }

int PilotageLumiere::getR() { return R; }

int PilotageLumiere::getG() { return G; }

int PilotageLumiere::getB() { return B; }

int PilotageLumiere::getW() { return W; }