#include "CPU.h"

#pragma region LOGIC BOAT
void CPU::InitCPUBoard()
{
	m_instanceCPUBoardBoat.Init();
	m_instanceCPUBoardAttack.Init();
}

void CPU::PlaceCPUBoats()
{
	//DEBUG TO DELETE
	bool debugActive = false;
	if (debugActive)
	{
		m_instanceCPUBoardBoat.DebugPlaceBoats();

		for (int i = 0;i < 5;i++)
		{
			m_maxHitNumber += m_BoatsArray[i];
		}
		return;
	}


	for (int boat = 0; boat < 5; )
	{

		pair<int, int> randomPair = RandomizeCase();
		//Debug
		// cout << "Bateau #" << boat << "tes coordonnes[" << randomPair.first << "; " << randomPair.second << "]" << endl;

		bool isVertical = IsVertical();

		bool isValidCases = true;
		for (int sizeBoat = 0; sizeBoat < m_BoatsArray[boat]; sizeBoat++)
		{
			int newRow = randomPair.first;
			int newColumn = randomPair.second;

			if (isVertical)
			{
				//A chaque tour j augmente la ligne de 1
				newRow += sizeBoat;
			}
			else
			{
				//A chaque tour j augmente la colonne de 1
				newColumn += sizeBoat;
			}

			//Code de Lavergne
			if (!m_instanceCPUBoardBoat.IsValidCase(newRow, newColumn) ||
				m_instanceCPUBoardBoat.IsCaseOccupied(pair<int, int>(newRow, newColumn)))
			{
				isValidCases = false;
				break;
			}
		}

		if (isValidCases)
		{
			int endRow = randomPair.first;
			int endColumn = randomPair.second;

			if (isVertical)//LLM
			{
				endRow += m_BoatsArray[boat] - 1;
			}
			else
			{
				endColumn += m_BoatsArray[boat] - 1;
			}

			m_instanceCPUBoardBoat.WriteBoatLocation(randomPair.first,randomPair.second,endRow,endColumn);

			//Lavergne encore. L incrementation peut etre dans la boucle elle meme
			boat++;
		}

	}

	m_maxHitNumber = 0;
	for (int i = 0;i < 5;i++) 
	{
		m_maxHitNumber += m_BoatsArray[i];
	}

	PrintCPUBoardBoat();
	system("pause");
}

void CPU::PrintCPUBoards()
{
	m_instanceCPUBoardAttack.Print();
	m_instanceCPUBoardBoat.Print();
}

void CPU::PrintCPUBoardAttack()
{
	m_instanceCPUBoardAttack.Print();
}

void CPU::PrintCPUBoardBoat()
{
	m_instanceCPUBoardBoat.Print();
}

#pragma endregion



pair<int, int> CPU::RandomizeCase()
{
	int randomLine = rand() % 10;
	int randomColumn = rand() % 10;

	return pair<int, int>(randomLine, randomColumn);
}

bool CPU::IsVertical() 
{
	return rand() % 2; // 0 ou 1 0 = false , 1 = true;
}

bool CPU::IsTouched(pair<int, int> pairOfCoordinates)//CPU vient de prendre un missile ou non
{
	if (m_instanceCPUBoardBoat.IsCaseOccupied(pairOfCoordinates))
	{

		HitCounter();
		if (IsDead()) 
		{
			return true;
		}

		cout << endl;
		cout << "          ." << endl;
		cout << "         ..." << endl;
		cout << "       .*****." << endl;
		cout << "     .*********." << endl;
		cout << "   .*************." << endl;
		cout << "  ***" << "\033[31m" << "BOOOOM!****" << "\033[0m" << endl;
		cout << "   '*************'" << endl;
		cout << "     '*********'" << endl;
		cout << "       '*****'" << endl;
		cout << "         '...'" << endl;
		cout << "           ." << endl;

		m_instanceCPUBoardAttack.SetCase(pairOfCoordinates, 'X');

		Sleep(1000);


		return true;
	}
	else 
	{
		cout << "\033[38;5;39m";
		cout << "             .                 " << endl;
		cout << "          .     .              " << endl;
		cout << "       ~~~~~~~~~~~~~           " << endl;
		cout << "     ~~~~~~~~~~~~~~~~~         " << endl;
		cout << "       ~~~~~~~~~~~~~           " << endl;
		cout << "          ~~~~~                " << endl;
		cout << "\033[0m";
		cout << "\033[38;5;208m";
		cout << "       TARGET MISSED           " << endl;
		cout << "\033[0m";
		Sleep(1000);
		
		return false;
	}

	
}
void CPU::HitCounter() 
{
	m_maxHitNumber--;
}
bool CPU::IsDead() 
{
	if (m_maxHitNumber == 0)
	{
		return true;
	}

	return false;
}

pair<int,int> CPU::AttackPlayer() 
{
	pair<int, int> coordinates;
	bool caseBusy;
	
	do
	{
		coordinates = RandomizeCase();

		caseBusy = m_instanceCPUBoardAttack.IsCaseOccupied(coordinates);
		
	} while (caseBusy);//Check if coordinate deja plein


	return coordinates;
}

void CPU::UpdateBoatsBoard(pair<int, int> CoordinatesPair, bool hasBeenTouched)
{
	char symbol = hasBeenTouched ? 'X' : 'O';

	m_instanceCPUBoardBoat.SetCase(CoordinatesPair.first, CoordinatesPair.second, symbol);

}

void CPU::UpdateAttackBoard(pair<int, int> CoordinatesPair, bool hasTouchedPlayer)
{
	char symbol = hasTouchedPlayer ? 'X' : 'O';

	m_instanceCPUBoardAttack.SetCase(CoordinatesPair, symbol);
	//cout << "Case de tir ajoutee a CPUBoardAttack";
	//PrintCPUBoardAttack();
	//system("pause");
}

#pragma region EffectPlayerIsTouched
void CPU::EffectTouchedPlayer(bool hasTouchedPlayer) 
{
	if (hasTouchedPlayer) 
	{
		cout << "                    ." << endl;
		cout << "                   ..." << endl;
		cout << "                 . * ." << endl;
		cout << "              .  * * *  ." << endl;
		cout << "            *  *  BOOM  *  *" << endl;
		cout << "              * * * * *" << endl;
		cout << "           .  * * * * * *  ." << endl;
		cout << "         *  * * * * * * * *  *" << endl;
		cout << "       .  * * * * * * * * * *  ." << endl;
		cout << "          * * * * * * * * *" << endl;
		cout << "             * * * * *" << endl;
		cout << "                * * *" << endl;
		cout << "                   *" << endl;

		Sleep(2000);
	}
	else
	{
		cout << "\033[38;5;39m";
		cout << "             .                 " << endl;
		cout << "          .     .              " << endl;
		cout << "       ~~~~~~~~~~~~~           " << endl;
		cout << "     ~~~~~~~~~~~~~~~~~         " << endl;
		cout << "       ~~~~~~~~~~~~~           " << endl;
		cout << "          ~~~~~                " << endl;
		cout << "\033[0m";
		cout << "\033[38;5;208m";
		cout << "       TARGET MISSED           " << endl;
		cout << "\033[0m";

		Sleep(1000);
	}
}
#pragma endregion

void CPU::ResetCPU() 
{
	m_hasTouchedPreviousTurn = false;

	m_instanceCPUBoardBoat.Reset();
	m_instanceCPUBoardAttack.Reset();
}

pair<int, int> CPU::CalculateNextMove(pair<int, int> LastCoordinatesSuccess)
{
	vector<char> vectorDirections = {'N', 'S', 'E','W'};
	
	while (!vectorDirections.empty())
	{
		int randomIndex = rand() % vectorDirections.size();//Tu crees un random entre 0 et 4 puisque le vector fait 4
														   //Mais si je mets size c est parce que je vais reduire le vector ensuite 
														   //donc on met pas 4 hard code 
														   //Car les index vont changes 

		char randomDirection = vectorDirections[randomIndex];//si random = 2 alors char = 'E' (au 1er tour)

		vectorDirections.erase(vectorDirections.begin() + randomIndex);//Degage cette direction du vector

		pair<int, int> NextPairCoordinates;
		if (randomDirection == 'N') 
		{
			NextPairCoordinates = { LastCoordinatesSuccess.first - 1, LastCoordinatesSuccess.second };
		}
		if (randomDirection == 'S')
		{
			NextPairCoordinates = { LastCoordinatesSuccess.first + 1, LastCoordinatesSuccess.second };
		}
		if (randomDirection == 'E')
		{
			NextPairCoordinates = { LastCoordinatesSuccess.first, LastCoordinatesSuccess.second+1 };
		}
		if (randomDirection == 'W')
		{
			NextPairCoordinates = { LastCoordinatesSuccess.first, LastCoordinatesSuccess.second-1 };
		}
		bool isValidCase = m_instanceCPUBoardBoat.IsValidCase(NextPairCoordinates.first, NextPairCoordinates.second);
		if (isValidCase) 
		{
			bool isCaseOccupied = m_instanceCPUBoardAttack.IsCaseOccupied(NextPairCoordinates);
			if (!isCaseOccupied)
			{
				return NextPairCoordinates;
			}
		}
		else
		{
			//Next direction
		}

		
	}

	// Les 4 points cardinaux
	int directions[4][2] =
	{
		{-1, 0}, // Haut
		{ 1, 0}, // Bas
		{ 0,-1}, // Gauche
		{ 0, 1}  // Droite
	};
	
	int randomDirection = rand() % 4;
	
	int randomRow = directions[randomDirection][0];
	int randomColumn = directions[randomDirection][randomDirection];

	for (int i = 0; i < 4; i++)
	{
		int newRow = NextCoordinates.first + directions[i][0];
		int newColumn = NextCoordinates.second + directions[i][1];

		// Vérification des limites
		if (newRow < 0 || newRow >= 10 ||
			newColumn < 0 || newColumn >= 10)
		{
			continue;
		}

		// Vérification si la case est libre
		if (!m_instanceCPUBoardAttack.IsCaseOccupied(pair<int, int>(newRow, newColumn)))
		{
			return pair<int, int>(newRow, newColumn);
		}
	}

	return pair<int, int>(-1, -1);
}

