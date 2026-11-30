#pragma once
class Lumiere
{
	int address;

	int R;
	int G;
	int B;
	int W;

public:
	Lumiere(int address, int R = 0, int G = 0, int B = 0, int W = 0);
	void setColor(int R = 0, int G = 0, int B = 0, int W = 0);
	int getAddress();
	void setAddress(int address);

	int getR() { return R; }
	int getG() { return G; }
	int getB() { return B; }
	int getW() { return W; }
};

