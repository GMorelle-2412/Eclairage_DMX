#include "PilotageLumiere.h"

PilotageLumiere::PilotageLumiere(int address, int R, int G, int B, int W)
{
	setAddress(address);
	setColor(R, G, B, W);
}


void PilotageLumiere::setColor(int R, int G, int B, int W)
{
	this->R = R;
	this->G = G;
	this->B = B;
	this->W = W;
}

int PilotageLumiere::getAddress()
{
	return address;
}

void PilotageLumiere::setAddress(int address)
{
	this->address = address;
}