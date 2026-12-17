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
	void PrintCPUBoardAttack();
	void PrintCPUBoardBoat();
	void PlaceCPUBoats();
	void UpdateAttackBoard(pair<int, int>, bool playerIsTouched);
	void UpdateBoatsBoard(pair<int, int> CoordinatesPair, bool hasTouchedPlayer);

	bool IsTouched(pair<int, int> pairOfCoordinates);
	pair<int, int> AttackPlayer();

	//EFFECTS
	void EffectTouchedPlayer(bool hasTouchedPlayer);

	//Death
	bool IsDead();

	//Test IA
	pair<int, int> CalculateNextMove(pair<int, int> NextCoordinates);

	//Reset
	void ResetCPU();
private :
	pair<int, int> RandomizeCase();
	bool IsVertical();

	//HIT
	void HitCounter();

	//Instances
	BoardBoat m_instanceCPUBoardBoat;
	BoardAttack m_instanceCPUBoardAttack;

	//Variables
	bool m_hasTouchedPreviousTurn = false;

	//HisBoats
	// currentPlacing boat{0,1,2,3,4}
	int m_BoatsArray[5] = { 5,4,3,3,2 };

	int m_maxHitNumber;//damage

	//Test AI
	bool m_isAISmart = false;//hehe
	pair<int, int> m_lastShootLocation;
};

