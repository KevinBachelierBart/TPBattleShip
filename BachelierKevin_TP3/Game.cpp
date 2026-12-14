#include <iostream>
#include "Game.h"

void Game::Run()
{
	//----------------------------------------------------------------------------------------
	cout << "\033[36m"; cout << "****** Tu es actuellement dans Game:: Run() ********"; cout << "\033[0m"; cout << "" << endl;
	//----------------------------------------------------------------------------------------
	//m_instancePlayer.EnterDashboard();
	//system("pause");

	Init();//Cette fonction va initialiser joueurs

	PreGameplay();//Preparation
	
	PlayerChoice();//Choix du joueur
	
	Gameplay();//Deroulement de la partie

	Endgame();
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
	
	//To delete
	m_instanceCPU.PrintCPUBoards();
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

	while (!m_GameOver) 
	{
		if (m_playerTurn)
		{
			m_instancePlayer.EnterDashboard();

			pair<int, int> attackTarget = m_instancePlayer.Attack();

			//Effect
			m_instancePlayer.EffectSendingMissile(attackTarget);

			//Ecris le tir dans board attack de player
			m_instancePlayer.WriteShotInBoardAttack(attackTarget, m_instanceCPU.IsTouched(attackTarget) ? 'X' : 'O');//Putain c'est beau
		}
		else
		{
			//CPU choisit coordonnes
			pair<int, int> CPUAttackCoordinates = m_instanceCPU.AttackPlayer();
			
			//Verif si touche
			bool isTouched = m_instancePlayer.IsTouched(CPUAttackCoordinates);
			
			//Effect Missile
			m_instancePlayer.EffectRecevingMissile();
			
			if (isTouched) 
			{
				string explosion[] =
				{
					"                    .",
					"                   ...",
					"                 . * .",
					"              .  * * *  .",
					"            *  *  BOOM  *  *",
					"              * * * * *",
					"           .  * * * * * *  .",
					"         *  * * * * * * * *  *",
					"       .  * * * * * * * * * *  .",
					"          * * * * * * * * *",
					"             * * * * *",
					"                * * *",
					"                   *"
				};

				for (int i = 0; i < 13; i++)
				{
					system("cls");

					for (int j = 0; j <= i; j++)
					{
						cout << explosion[j] << endl;
					}

					Sleep(100);
				}

				Sleep(500);
			}
			else 
			{
				cout << "Pas touche" << endl;

			}
			system("pause");
			//Met a jour son tableau
			m_instanceCPU.UpdateAttackBoard(CPUAttackCoordinates, isTouched);

			//Debug //Montre moi CPU tableau
			m_instanceCPU.PrintCPUBoards();

			system("pause");
		}
		
		m_playerTurn = !m_playerTurn;


	}

}

void Game::Endgame() 
{
	//----------------------------------------------------------------------------------------
	cout << "\033[36m"; cout << "****** Tu es actuellement dans Game:: Endgame() ********"; cout << "\033[0m"; cout << "" << endl;
	//----------------------------------------------------------------------------------------
}