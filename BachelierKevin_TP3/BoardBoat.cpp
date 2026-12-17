#include <iostream>
#include "BoardBoat.h"

using std::cout;
using std::endl;


//LOGIC BOARD 10x10
void BoardBoat::Init() //Creation d un tableau de 2 vectors
{
	for(int i = 0; i < 10; i++)
	{
		m_boardBoat.push_back(vector<char>());

		for (int j = 0; j < 10; j++) 
		{
			m_boardBoat[i].push_back('~');
		}
	}
}

void BoardBoat::DebugPlaceBoats()//Peut degager
{
	
	// Ligne A
	WriteBoatLocation(0, 0, 0, 4); // Bateau de 5 cases

	// Ligne B
	WriteBoatLocation(1, 0, 1, 3); // Bateau de 4 cases

	// Ligne C
	WriteBoatLocation(2, 0, 2, 2); // Bateau de 3 cases

	// Ligne D
	WriteBoatLocation(3, 0, 3, 2); // Bateau de 3 cases

	// Ligne E
	WriteBoatLocation(4, 0, 4, 1); // Bateau de 2 cases
}

void BoardBoat::PrintPlacedBoats() 
{
	//list<vector<pair<int, int>>>::iterator == auto
	//C est un iterator
	//Le * veut dire l oppose de &
	//QUE FAIT CETTE FONCTION ? Parcours une liste depuis le debut, jusqua la fin, dans cette liste, parcours le vector du debut a la fin
	for (list<vector<pair<int, int>>>::iterator iter = m_listBoatsSaved.begin(); iter != m_listBoatsSaved.end(); iter++)
		// for (int eachBoat = 0; eachBoat < m_listBoatsSaved.size(); eachBoat++)//Pour chaque bateau dans la liste
	{
		vector<pair<int, int>> currentBoat = (*iter);
		for (vector<pair<int, int>>::iterator iter2 = currentBoat.begin(); iter2 != currentBoat.end(); iter2++) //Et pour chaque case contenu dans le vector
		{
			pair<int, int> coord = (*iter2);
			SetCase(coord.first, coord.second, 'B');
		}
	}
}

void BoardBoat::Print()//Ce tableau se printera pas sans le Init 
{
	cout << "=================BOATS BOARD===================" << endl << "   ";
	if (m_isMergingOverBoat) 
	{
		cout << "\033[1;31m"
			<< "!!!!!!!!!!!!!TU NE PEUX PAS PLACER UN BATEAU PAR-DESSUS UN BATEAU!!!!!!!!!!!!!"
			<< "\033[0m" << endl;
	}
	for (int j = 0; j < m_boardBoat.size(); j++)
	{
		cout << " " << j << "  ";
	}
	cout << endl;

	for (int i = 0; i < m_boardBoat.size(); i++)
	{
		cout << (char)(i+65) << " | ";
		for (int j = 0; j < m_boardBoat[i].size(); j++)
		{
			if (m_boardBoat[i][j] == 'B')
				cout << "\033[38;5;208m";

			if (m_boardBoat[i][j] == '~')
				cout << "\033[34m";

			if (m_boardBoat[i][j] == 'X')
				cout << "\033[31m";

			if (m_boardBoat[i][j] == 'O')
				cout << "\033[33m";

			cout << m_boardBoat[i][j];

			cout << "\033[0m";
			cout << " | ";


		}
		if (i == 1)
		{
			cout << "--------------LEGENDE------------|";
		}
		if (i == 2)
		{
			cout << "\033[1;94m" << "~" << "\033[0m" << " = Case libre";
		}
		if (i == 3)
		{
			cout << "\033[38;5;208m"<< "B" << "\033[0m" << " = Bateau";
		}

		if (m_allBoatsPlaced == false) 
		{
			if (i == 4)
			{
				cout << "------------CONSIGNES------------|";
			}
			if (i == 5)
			{
				cout << "WASD pour deplacer le bateau";
			}
			if (i == 6)
			{
				cout << "Presse o pour valider la position";
			}
			if (i == 7)
			{
				cout << "---------------------------------|";
			}
		}
		
		
		if (!m_isMergingOverBoat)
		{
			if (m_UX_CantRotate) 
			{
				if (i == 8)
				{
					cout << "\033[31m";
					cout << "--!!DANGER!!---TU NE PEUX PAS PIVOTER-----!!DANGER!!------|";
					cout << "\033[0m";
				}
				if (i == 9)
				{
					cout << "\033[31m";
					cout << "-----------PAS ASSEZ DE PLACE POUR CA----------|";
					cout << "\033[0m";
				}
				m_UX_CantRotate = false;
			}	
		}
		else//Bizarrement je le vois pas
		{
			if (i == 8)
			{
				cout << "\033[31m";
				cout << "--!!DANGER!!---TU NE PEUX PAS PLACER-----!!DANGER!!------|";
				cout << "\033[0m";
			}
			if (i == 9)
			{
				cout << "\033[31m";
				cout << "-----------UN BATEAU PAR-DESSUS UN AUTRE BATEAU----------|";
				cout << "\033[0m";
			}

			m_isMergingOverBoat = false;
		}
		cout << endl << "  |---------------------------------------|" << endl;
	}
}

void BoardBoat::SetCase(int i, int j, char token)//Depose un token dans le tableau
{
	m_boardBoat[i][j] = token;
}

void BoardBoat::WriteBoatLocation(int iStart, int jStart, int iEnd, int jEnd)//Va ecrire le bateau 
																			//selectionne dans le board
{
	vector< pair<int, int>> boatCoordinates;

	if(iStart == iEnd)//Boat is horizontal
	{
		for (int j = jStart; j <= jEnd; j++)
		{
			SetCase(iStart, j, 'B');
			boatCoordinates.push_back({ iStart, j });
		}
	}
	else//Boat is vertical
	{
		for (int i = iStart; i <= iEnd; i++)
		{
			SetCase(i, jStart, 'B');
			boatCoordinates.push_back({ i, jStart });
		}
	}
	m_listBoatsSaved.push_back(boatCoordinates);

}

bool BoardBoat::IsValidCase(int iChecked, int jChecked)
{
	if(!IsInsideBoard(iChecked, jChecked))
	{
		return false;
	}

	return true;
}

bool BoardBoat::IsInsideBoard(int iChecked, int jChecked)
{
	//check quand tu peux pas y aller
	if (iChecked >= m_boardBoat.size() || iChecked < 0)// si iChecked >= m_boardBoat.size()
	{
		return false;//tu es a l'ext du board
	}
	if (jChecked >= m_boardBoat[iChecked].size() || jChecked < 0)
	{
		return false;//tu es a l'ext du board
	}

	return true;

}

bool BoardBoat::IsCaseOccupied(pair<int, int> pairOfCoordinates)
{
	return m_boardBoat[pairOfCoordinates.first][pairOfCoordinates.second] == 'B';
}

//LLM
//Checking For placing boat
//Bien que je pige un peu le auto, c est clairement pas mon code
bool BoardBoat::IsBoatPositionAvailable(int iStart, int jStart, int iEnd, int jEnd)
{
	for (const auto& boat : m_listBoatsSaved)
	{
		for (const auto& coordinate : boat)
		{
			// Bateau horizontal
			if (iStart == iEnd)
			{
				for (int j = jStart; j <= jEnd; j++)
				{
					if (coordinate.first == iStart && coordinate.second == j)
					{
						return false;
					}
				}
			}
			// Bateau vertical
			else
			{
				for (int i = iStart; i <= iEnd; i++)
				{
					if (coordinate.first == i && coordinate.second == jStart)
					{
						return false;
					}
				}
			}
		}
	}

	return true;
}

void BoardBoat::Reset()
{
	// Reset du tableau
	for (int i = 0; i < m_boardBoat.size(); i++)
	{
		for (int j = 0; j < m_boardBoat[i].size(); j++)
		{
			m_boardBoat[i][j] = '~';
		}
	}

	m_boardBoat.clear();
	m_listBoatsSaved.clear();

	m_isMergingOverBoat = false;
	m_UX_CantRotate = false;
	m_allBoatsPlaced = false;
}