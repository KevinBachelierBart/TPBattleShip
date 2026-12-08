#include <iostream>
#include "Game.h"

void Game::Run()
{
	//----------------------------------------------------------------------------------------
	cout << "\033[36m"; cout << "****** Tu es actuellement dans Game:: Run() ********"; cout << "\033[0m"; cout << "" << endl;
	//----------------------------------------------------------------------------------------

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

	m_instancePlayer.PlaceBoats();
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

#pragma region DEBUG
	//---------------------------------DEBUG-----------------------------------------------
	cout << "\033[34m" << "playerTurn = " << m_playerTurn << "\033[0m";
	cout << "" << endl;
	//---------------------------------DEBUG-----------------------------------------------
#pragma endregion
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
			cout << "+--------------------------------------+" << endl;
			cout << "|            A TOI DE JOUER            |" << endl;
			cout << "+--------------------------------------+" << endl;

			pair<int, int> attackTarget = m_instancePlayer.Attack();

			#pragma region Effect Missile
			string text = "Missile parti vers [" + std::to_string(attackTarget.first) + ";" + std::to_string(attackTarget.second) + "]";
			cout << endl;

			int currentLetter = 1;
			while (currentLetter <= text.size())
			{
				system("cls");
				for (int i = 0; i < currentLetter; i++)
				{
					cout << text[i];
				}
				Sleep(50);
				currentLetter++;
			}
			Sleep(1000);
			#pragma endregion

			m_instancePlayer.WriteShotInBoardAttack(attackTarget, m_instanceCPU.IsTouched(attackTarget) ? 'X' : 'O');//Putain c'est beau
		}
		else
		{
			pair<int, int> CPUAttackCoordinates = m_instanceCPU.AttackPlayer();
			
			//MAX comment faire pour garder les coordonnes du CPU et de savoir s il a touche ?
			bool isTouched = m_instancePlayer.IsTouched(CPUAttackCoordinates);

			m_instanceCPU.UpdateAttackBoard(CPUAttackCoordinates, isTouched);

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