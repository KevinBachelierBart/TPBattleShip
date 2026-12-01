#pragma once
#include "BoardBoat.h"
#include "BoardAttack.h"
#include <string>

class Player
{
public :
	void InitPlayerBoard();
	void PrintBoards();
	void PlaceBoats();
	void Attack();
	// bool void HitAt(); Blesser Hurt


private :
	//Fonctions
	void MoveBoatInsideBoard(int currentPlacingBoat, int dirI, int dirJ);
	void GetCoordinateFromString();

	//Instances
	BoardBoat m_instanceBoardBoat;
	BoardAttack m_instanceBoardAttack;

	//Variables
	bool m_boatPlaced = false;
	int m_boatI = 0;//Position i
	int m_boatJ = 0;//position j
	std::string m_coordinateAttack;

	//MyBoats
	// currentPlacing boat{0,1,2,3,4}
	int m_BoatsArray[5] = {5,4,3,3,2};
};

