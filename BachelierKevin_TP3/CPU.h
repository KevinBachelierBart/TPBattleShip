#pragma once
#include "BoardBoat.h"
#include "BoardAttack.h"
using std::pair;


class CPU
{
public:
	void InitCPUBoard();
	void PrintBoards();
	void PlaceCPUBoats();
private :
	pair<bool, int> RandomizeCase();


	//Instances
	BoardBoat m_instanceCPUBoardBoat;
	BoardAttack m_instanceCPUBoardAttack;

	//HisBoats
	// currentPlacing boat{0,1,2,3,4}
	int m_BoatsArray[5] = { 5,4,3,3,2 };
};

