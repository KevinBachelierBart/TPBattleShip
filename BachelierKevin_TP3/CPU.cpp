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

		bool isValidCases = true;
		for (int sizeBoat = 0; sizeBoat < m_BoatsArray[boat]; sizeBoat++)
		{
			//MAX Vertical here to add
			isValidCases = m_instanceCPUBoardBoat.IsValidCase(randomPair.first, randomPair.second + sizeBoat) &&
				!m_instanceCPUBoardBoat.IsCaseOccupied(pair<int, int>(randomPair.first, randomPair.second + sizeBoat));
			if (!isValidCases)
				break;

		}

		if (isValidCases)
		{
			// place le bateau actuel
			m_instanceCPUBoardBoat.WriteBoatLocation(randomPair.first, randomPair.second, randomPair.first, randomPair.second + m_BoatsArray[boat] - 1);
			boat++;
		}

	}

	m_maxHitNumber = 0;
	for (int i = 0;i < 5;i++) 
	{
		m_maxHitNumber += m_BoatsArray[i];
	}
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

