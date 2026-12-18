#pragma once
#include "BoardBoat.h"
#include "Player.h"
#include "CPU.h"
#include <windows.h> // for sleep

using std::cout;
using std::cin;
using std::endl;

class Game
{
public:
	void Run();
	void Init();
	void PlayerChoice();
	void PreGameplay();
	void Gameplay();
	void Endgame();
	void Reset();
private :
	Player m_instancePlayer;
	CPU m_instanceCPU;
	

	//Player choice
	char m_charPlayerTurn = ' ';
	bool m_playerTurn = false;
	bool m_playerHasWon = false;

	//Gameplay
	bool m_gameOver;
	bool m_keepPlaying = true;

	//CPU
	pair<int, int> CPUNextCoordinate;
	////DASHBOARD NOT USED ANYMORE
	//void EnterDashboard();
	//void DashboardChoice(int dashBoardChoice);
};

/*
-----------|AJOUT A METTRE|---------------
IA turn vertical 
-----------|BUG|---------------
Mettre a jour Attack board player
*/


//LAVERGNE TIPS :
/*

vector<vector<pair<int, int>> boatPositions;
 [ ]
 boatPositions.push_back(vector<pair<int, int>>());
 [ [] ]
 boatPositions[0].push_back(pair<int, int>(5, 5));
 [ [ (5. 5), (5, 4), (5, 3) ] ]


--MEMO------------------------ 
Nettoye la liste au complet
	//m_list.clear();
*/
