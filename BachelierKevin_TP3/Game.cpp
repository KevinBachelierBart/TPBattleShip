#include <iostream>
#include "Game.h"

void Game::Run()
{
	//----------------------------------------------------------------------------------------
	cout << "\033[36m"; cout << "****** Tu es actuellement dans Game:: Run() ********"; cout << "\033[0m"; cout << "" << endl;
	//----------------------------------------------------------------------------------------

	while (m_keepPlaying) 
	{
		Init();//Cette fonction va initialiser joueurs

		PreGameplay();//Preparation des bateaux
	
		PlayerChoice();//Choix du joueur
	
		Gameplay();//Deroulement de la partie

		Endgame();
	}


}
//****************************************************************************************************************
//****************************************************************************************************************
//****************************************************************************************************************

void Game::Init()
{
	//----------------------------------------------------------------------------------------
	cout << "\033[36m";cout << "****** Tu es actuellement dans Game:: Init() ********";cout << "\033[0m";cout << "" << endl;
	//----------------------------------------------------------------------------------------
	
	m_instancePlayer.InitPlayerBoard();
	m_instanceCPU.InitCPUBoard();

	//----------------------------------------------------------------------------------------
	cout << "\033[36m"; cout << "INITIALIZATION OVER"; cout << "\033[0m"; cout << "" << endl;
	//----------------------------------------------------------------------------------------

}

void Game:: PreGameplay()
{
	//----------------------------------------------------------------------------------------
	cout << "\033[36m"; cout << "****** Tu es actuellement dans Game:: PreGameplay() ********"; cout << "\033[0m"; cout << "" << endl;
	//----------------------------------------------------------------------------------------

	m_instancePlayer.MoveBoats();
	m_instanceCPU.PlaceCPUBoats();
}

void Game::PlayerChoice()
{
	//----------------------------------------------------------------------------------------
	cout << "\033[36m";cout << "****** Tu es actuellement dans Game:: PlayerChoice() ********"; cout << "\033[0m";cout << "" << endl;
	//----------------------------------------------------------------------------------------
	do
	{
		cout << "Veux-tu jouer en premier ? ";
		cout << "\033[1;31m" << "o/n " << "\033[0m" << endl;
		cin >> m_charPlayerTurn;

		m_charPlayerTurn == 'o' ? m_playerTurn = true : m_playerTurn = false;
	} while (m_charPlayerTurn != 'o' && m_charPlayerTurn != 'n');

}

void Game:: Gameplay()
{
	//----------------------------------------------------------------------------------------
	cout << "\033[36m"; cout << "****** Tu es actuellement dans Game:: Gameplay() ********"; cout << "\033[0m"; cout << "" << endl;
	//----------------------------------------------------------------------------------------

	while (!m_gameOver) 
	{
		if (m_playerTurn)
		{
			pair<int, int> attackTarget;
			int fakeMessage  = 0;
			do
			{
				if (fakeMessage != 0) 
				{
					cout << "\033[31m" << "COORDONNES DEJA PRISES" << "\033[0m";
					Sleep(500);
				}
				attackTarget=m_instancePlayer.Attack();

				fakeMessage++;
			} while (m_instancePlayer.IsCaseBusy(attackTarget));//Check if coordinate deja plein
			

			//Effect
			m_instancePlayer.EffectSendingMissile(attackTarget);

			//Creation d un bool si tu as touche
			bool HasTouchedCPU = m_instanceCPU.IsTouched(attackTarget);
			
			//Check si tu es mort
			if (m_instanceCPU.IsDead())
			{
				m_gameOver = true;
				m_playerHasWon = true;
				break;
			}
			//Ecris le tir dans board attack de player
			m_instancePlayer.WriteShotInBoardAttack(attackTarget, HasTouchedCPU ? 'X' : 'O');

			//Ecris le tir dans le board des bateaux de CPU
			m_instanceCPU.UpdateBoatsBoard(attackTarget, HasTouchedCPU);


			
			system("cls");
		}
		else
		{
			system("cls");
			//CPU choisit coordonnes random + check si deja pleine sur le attack board
			pair<int, int> CPUAttackCoordinates = m_instanceCPU.AttackPlayer();
			
			//Effect Missile qui arrive sur le player
			m_instancePlayer.EffectRecevingMissile(CPUAttackCoordinates);

			//Verif si touche + effect selon le bool + ecriture dans le boardboat du player
			bool hasTouchedPlayer = m_instancePlayer.IsTouched(CPUAttackCoordinates);
			
			//Check si tu es mort
			if (m_instancePlayer.IsDead()) 
			{
				m_gameOver = true;
				break;
			}

			//Met a jour  tableau CPU
			m_instanceCPU.UpdateAttackBoard(CPUAttackCoordinates, hasTouchedPlayer);
		}
		
		system("cls");

		//Effect changement de joueur
		for (int i = 0; i < 4; i++)
		{
			system("cls");

			cout << "\n\n\n";
			cout << "       >>>>>>>>>>>>>>>>>>>>>>>" << endl;
			cout << "          CHANGEMENT DE JOUEUR" << endl;
			cout << "       >>>>>>>>>>>>>>>>>>>>>>>" << endl;

			Sleep(150);

			system("cls");

			cout << "\n\n\n";
			cout << "       <<<<<<<<<<<<<<<<<<<<<<<" << endl;
			cout << "          CHANGEMENT DE JOUEUR" << endl;
			cout << "       <<<<<<<<<<<<<<<<<<<<<<<" << endl;

			Sleep(150);
		}
		m_playerTurn = !m_playerTurn;
	}

}

void Game::Endgame() 
{
	//----------------------------------------------------------------------------------------
	cout << "\033[36m"; cout << "****** Tu es actuellement dans Game:: Endgame() ********"; cout << "\033[0m"; cout << "" << endl;
	//----------------------------------------------------------------------------------------

	system("cls");
	// Couleurs
#define VERT "\033[38;5;46m"
#define ORANGE "\033[38;5;208m"
#define RED "\033[31m"
#define RESET "\033[0m"
	std::string textWinner;
	m_playerHasWon == true ? textWinner = "BRAVO ! YOU WON !" : "YOU LOST...";

	cout << VERT;
	cout << "\033[1m";

	cout << " +------------------------------------------------+\n";
	cout << " | BATTLESHIP                        TERMINAL v4.8|\n";
	cout << " |================================================|\n";
	cout << " |SYSTEM: ONLINE       CPU: 486      MEMORY: 640KB|\n";
	cout << " |================================================|\n";
	cout << " |                  " << ORANGE << textWinner << VERT << "                     | " << endl;
	cout << " |------------------------------------------------|\n";
	cout << " |[" << ORANGE << "OPTIONS" << VERT << "]                                       |\n";
	cout << " |                                                |\n";
	cout << " |[" << ORANGE << "0" << VERT << "] CLOSE THE APP                             |\n";
	cout << " |[" << ORANGE << "1" << VERT << "]" << RED << " REPLAY" << VERT << "                           | \n";
	cout << " |================================================|\n";
	cout << " |================================================|\n";
	cout << " |                       PROPERTY OF KEVIN TRAMP  |\n";
	cout << " +------------------------------------------------+\n";


	int choiceKeepPlaying = -1;
	cout << "CHOIX:" << ORANGE;
	cin >> choiceKeepPlaying;
	cout << RESET;

	if (choiceKeepPlaying == 0)
	{
		
	}
	else if(choiceKeepPlaying ==1)
	{
		m_keepPlaying = true;
		Reset();
	}




}


void Game::Reset() 
{
	m_instancePlayer.ResetPlayer();
	m_instanceCPU.ResetCPU();

}

#pragma region Dashboard
void Game::EnterDashboard()
{
	if (m_instancePlayer.m_enableDashBoard)
	{
		system("cls");
		// Couleurs
#define VERT "\033[38;5;46m"
#define ORANGE "\033[38;5;208m"
#define RED "\033[31m"
#define RESET "\033[0m"

		cout << VERT;
		cout << "\033[1m";

		cout << " +------------------------------------------------+\n";
		cout << " | BATTLESHIP                        TERMINAL v4.8|\n";
		cout << " |================================================|\n";
		cout << " |SYSTEM: ONLINE       CPU: 486      MEMORY: 640KB|\n";
		cout << " |================================================|\n";
		cout << " |                  " << ORANGE << "YOUR TURN" << VERT << "                     | " << endl;
		cout << " |------------------------------------------------|\n";
		cout << " |[" << ORANGE << "OPTIONS" << VERT << "]                                       |\n";
		cout << " |                                                |\n";
		cout << " |[" << ORANGE << "0" << VERT << "]" << RED << " SHOOT THAT F%CKER" << VERT << "                           | \n";
		cout << " |[" << ORANGE << "1" << VERT << "] SEE BOAT BOARD                              |\n";
		cout << " |[" << ORANGE << "2" << VERT << "] SEE ATTACK BOARD                            |\n";
		cout << " |================================================|\n";
		cout << " |[" << ORANGE << "DEBUG OPTIONS" << VERT << "]                                 |\n";
		cout << " |[7] SEE CPU ATTACK BOARD                        |\n";
		cout << " |[8] SEE CPU BOAT BOARD                          |\n";
		cout << " |[9] DON'T SHOW THIS STUPID BOARD EVER AGAIN     |\n";
		cout << " |================================================|\n";
		cout << " |                       PROPERTY OF KEVIN TRAMP  |\n";
		cout << " +------------------------------------------------+\n";


		int dashBoardChoice = -1;
		cout << "CHOIX:" << ORANGE;
		cin >> dashBoardChoice;
		cout << RESET;


		DashboardChoice(dashBoardChoice);
	}

}

void Game::DashboardChoice(int dashBoardChoice)
{
	if (dashBoardChoice == 0)//SHOOT THAT F%CKER 
	{
		return;
	}
	if (dashBoardChoice == 1)//SEE BOAT BOARD 
	{
		system("cls");
		m_instancePlayer.PrintBoatsBoard();
		Sleep(3000);
		EnterDashboard();
	}
	if (dashBoardChoice == 2)//SEE ATTACK BOARD 
	{
		system("cls");
		m_instancePlayer.PrintAttackBoard();
		Sleep(3000);
		EnterDashboard();
	}

	if (dashBoardChoice == 7)//SEE CPU ATTACK BOARD  
	{
		system("cls");
		m_instancePlayer.PrintAttackBoard();
		Sleep(3000);
		EnterDashboard();
	}
	if (dashBoardChoice == 8)//SEE CPU BOAT BOARD 
	{
		system("cls");
		m_instanceCPU.PrintCPUBoardBoat();
		Sleep(3000);
		EnterDashboard();
	}
	if (dashBoardChoice == 9)//DON'T SHOW THIS STUPID BOARD EVER AGAIN
	{
		system("cls");
		m_instancePlayer.m_enableDashBoard = false;
	}
}
#pragma endregion
