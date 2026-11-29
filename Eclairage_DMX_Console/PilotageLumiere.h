#pragma once

#include <Windows.h>
#include <iostream>
#include <string>
#include "DasHard.h"

#define MAX 512

using namespace std;

class PilotageLumiere{
	
private:
	typedef int(__cdecl* CommandFn)(int, int, unsigned char*);
	CommandFn com_dmx = nullptr;

	unsigned char tab_envoi[MAX];

	HMODULE m_dll = nullptr;
	bool open = false;
	int  t_version = 0;
	string lastError;
	
public :
	int address;
	int R;
	int G;
	int B;
	int W;

	//returns this
	void set_address(int addr)				  { this->address = addr; }
	void set_rgbw(int R, int G, int B, int W) { this->R = R; this->G = G; this->B = B; this->W = W;}

	//Fonctions
	PilotageLumiere(int addr = 0, int R = 0, int G = 0, int B = 0, int W = 0);
	int start();
	int sauve_channel(int channel, unsigned char value);
	int envoi();
	int vanish();
	int end();
	~PilotageLumiere();
};