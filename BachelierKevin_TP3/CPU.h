#pragma once
#include <iostream>
#include "BoardBoat.h"
#include "BoardAttack.h"
#include <windows.h> // for sleep


using std::pair;
using std::cout;
using std::cin;
using std::endl;

class CPU
{
public:
	void InitCPUBoard();
	void PrintCPUBoards();
	void PlaceCPUBoats();
	bool IsTouched(pair<int, int> pairOfCoordinates);
private :
	pair<int, int> RandomizeCase();
	bool RandomizeDirection();

	//Instances
	BoardBoat m_instanceCPUBoardBoat;
	BoardAttack m_instanceCPUBoardAttack;

	//HisBoats
	// currentPlacing boat{0,1,2,3,4}
	int m_BoatsArray[5] = { 5,4,3,3,2 };
};

