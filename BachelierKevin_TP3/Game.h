#pragma once
#include "BoardBoat.h"
#include "Player.h"

class Game
{
public:
	void Run();
	void Init();
	void PlayerChoice();
	void PreGameplay();
	void Gameplay();

private :
	//Tableau de ma classe Player
	Player m_instancePlayer;

	

	//Player choice
	char m_charPlayerTurn = ' ';
	bool m_playerTurn = false;

	//Gameplay
	bool m_GameOver;

};

