#pragma once
#include "BoardBoat.h"
#include "BoardAttack.h"
#include <windows.h> // for sleep
#include <string>
#include <list>

using std::string;
using std::list;
using std::pair;

class Player
{
public :
	void InitPlayerBoard();
	void PrintBoards();
	void PrintAttackBoard();
	void PrintBoatsBoard();
	void MoveBoats();
	pair<int, int> Attack();
	void WriteShotInBoardAttack(pair <int, int> Coordinates, char token);
	void WriteShotInBoardBoat(pair <int, int> Coordinates, char token);
	bool IsTouched(pair<int, int> pairOfCoordinates);
	bool IsCaseBusy(pair<int, int> pairOfCoordinates);

	//Reset
	void ResetPlayer();


	//EFFECT
	void EffectSendingMissile(pair<int, int>);
	void EffectRecevingMissile(pair<int, int> CPUAttackCoordinates);

	//DASHBOARD
	void DashboardChoice(int dashBoardChoice);
	bool m_enableDashBoard = true;


	//Death
	bool IsDead();
private :
	//Fonctions
	void MoveBoatInsideBoard(int currentPlacingBoat, int dirI, int dirJ);
	bool CheckShootValid(int Line, int Column);
	void Rotate(int currentBoat);


	//Instances
	BoardBoat m_instanceBoardBoat;
	BoardAttack m_instanceBoardAttack;

	//Variables
	bool m_boatPlaced = false;
	int m_boatI = 0;//Position i
	int m_boatJ = 0;//position j
	string m_coordinateAttack;
	bool m_isBoatVertical = false;
	
	//HIT
	void HitCounter();
	int m_maxHitNumber;

	//MyBoats
	// currentPlacing boat{0,1,2,3,4}
	int m_BoatsArray[5] = {5,4,3,3,2};

	//List
	list<pair <int, int> > m_listPairMerging;
};

