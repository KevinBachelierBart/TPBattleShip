#include <iostream>
#include "Game.h"

using std::cout;
using std::cin;
using std::endl;

void Game::Run()
{
	//----------------------------------------------------------------------------------------
	cout << "\033[36m"; cout << "****** Tu es actuellement dans Game:: Run() ********"; cout << "\033[0m"; cout << "" << endl;
	//----------------------------------------------------------------------------------------

	Init();//Cette fonction va initialiser joueurs

	PreGameplay();//Preparation
	
	PlayerChoice();//Choix du joueur
	
	Gameplay();//Deroulement de la partie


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

	//while (!m_GameOver) 
	//{
		if (m_playerTurn)
		{
			cout << "Joueur joue" << endl;

			m_instancePlayer.Attack();
			//Joueur choisit une case ou tirer
		}
		else
		{
			cout << "AI joue" << endl;
		}


	//}
	system("pause");

}