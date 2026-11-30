#include "Lumiere.h"

Lumiere::Lumiere(int address, int R, int G, int B, int W)
{
	setAddress(address);
	setColor(R, G, B, W);
}

void Lumiere::setColor(int R, int G, int B, int W)
{
	this->R = R;
	this->G = G;
	this->B = B;
	this->W = W;
}

int Lumiere::getAddress()
{
	return address;
}

void Lumiere::setAddress(int address)
{
	this->address = address;
}
