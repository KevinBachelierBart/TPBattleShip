#include <iostream>
#include "BoardAttack.h"

using std::cout;
using std::endl;

//LOGIC BOARD 10x10
void BoardAttack::Init() //Creation d un tableau de 2 vectors
{
	for (int i = 0; i < 10; i++)
	{
		m_boardAttack.push_back(vector<char>());

		for (int j = 0; j < 10; j++)
		{
			m_boardAttack[i].push_back(' ');
		}
	}
}

void BoardAttack::Print()//Ce tableau se printera pas sans le Init 
{
	cout << "\033[31m" << "================ATTACK BOARD===============" << "\033[0m" << endl << "   ";;
	for (int j = 0; j < m_boardAttack.size(); j++)
	{
		cout << " " << j << "  ";
	}
	cout << endl;
	
	for (int i = 0; i < m_boardAttack.size(); i++)
	{
		cout << (char)(i + 65) << " | ";
		for (int j = 0; j < m_boardAttack[i].size(); j++)
		{
			if (m_boardAttack[i][j] == 'X')
				cout << "\033[31m";
			if (m_boardAttack[i][j] == 'O')
				cout << "\033[36m";
			
			cout << m_boardAttack[i][j] << "\033[0m" << " | ";
		}
		
		if (i == 2)
		{
			cout << "\033[31m" << " X "<< "\033[0m"  << " = Bateau touche";
		}
		if (i == 4) 
		{
			cout << "\033[36m" << " O " << "\033[0m" <<"= Tir dans l'eau";
		}
		
		cout << endl << "  |---------------------------------------|" << endl;
	}
}

bool BoardAttack::IsCaseOccupied(pair<int, int> pairOfCoordinates)
{
	return m_boardAttack[pairOfCoordinates.first][pairOfCoordinates.second] == 'X' 
		|| m_boardAttack[pairOfCoordinates.first][pairOfCoordinates.second] == 'O';
}

void BoardAttack::SetCase(pair <int, int> Coordinates, char token)
{
	m_boardAttack[Coordinates.first][Coordinates.second] = token;
}

void BoardAttack::Reset()
{
	for (int i = 0; i < m_boardAttack.size(); i++)
	{
		for (int j = 0; j < m_boardAttack[i].size(); j++)
		{
			m_boardAttack[i][j] = ' ';
		}
	}

	m_boardAttack.clear();
}



