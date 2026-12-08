#include "CPU.h"

void CPU::InitCPUBoard()
{
	m_instanceCPUBoardBoat.Init();
	m_instanceCPUBoardAttack.Init();
}

void CPU::PlaceCPUBoats() 
{
	for (int boat = 0; boat < 5; )
	{

		pair<int, int> randomPair = RandomizeCase();
		cout << "Bateau #" << boat << "tes coordonnes[" << randomPair.first << "; " << randomPair.second << "]" << endl;

		bool isValidCases = true;
		for (int sizeBoat = 0; sizeBoat < m_BoatsArray[boat]; sizeBoat++) 
		{
			isValidCases = m_instanceCPUBoardBoat.IsValidCase(randomPair.first, randomPair.second + sizeBoat) && 
						  !m_instanceCPUBoardBoat.IsCaseOccupied(pair<int, int>(randomPair.first, randomPair.second + sizeBoat));
			if (!isValidCases)
				break;

		}
		
		if (isValidCases)
		{
			// place le bateau actuel
			m_instanceCPUBoardBoat.SaveBoatLocation(randomPair.first, randomPair.second, randomPair.first, randomPair.second + m_BoatsArray[boat] - 1);
			boat++;
		}


		/*RANDOMIZE
		for (int sizeBoat = 0; sizeBoat < m_BoatsArray[boat]; sizeBoat++)
		{
			

			m_instanceCPUBoardBoat.SetCase(randomLine.first, sizeBoat, 'B');
			cout << "tu es lu" << sizeBoat << endl;
		}*/
		//	system("pause");
		//
		//if (RandomizeDirection())//horizontal 
		//{
		//	
		//}
		//else //vertical
		//{
		//	

		//	for (int sizeBoat = 0; sizeBoat < m_BoatsArray[boat]; sizeBoat++)
		//	{
		//		pair<int, int> randomColumn = RandomizeCase();
		//		m_instanceCPUBoardBoat.SetCase(sizeBoat, randomColumn.second, 'B');
		//	}
		//}
		
	}
}

void CPU::PrintCPUBoards()
{
	m_instanceCPUBoardAttack.Print();
	m_instanceCPUBoardBoat.Print();
	cout << "\033[35m" << "ceci sont les tableaux de ton CPU" << "\033[0m" << endl;
	system("pause");
}

pair<int, int> CPU::RandomizeCase()
{
	int randomLine = rand() % 10;
	int randomColumn = rand() % 10;

	cout << "randomLine : " << randomLine << endl;
	cout << "randomColumn : " << randomColumn << endl;

	return pair<int, int>(randomLine, randomColumn);
}

bool CPU::RandomizeDirection() 
{
	int direction = rand() % 2;
	bool isHorizontal;
	direction == 0 ? isHorizontal = true : isHorizontal = false;

	return isHorizontal;
}

bool CPU::IsTouched(pair<int, int> pairOfCoordinates)
{
	if (m_instanceCPUBoardBoat.IsCaseOccupied(pairOfCoordinates))
	{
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

		Sleep(2000);
		return true;
	}
	else 
	{
		cout << endl;
		cout << "-------------------------\n";
		cout << "          TIR RATE !\n";
		cout << "-------------------------\n";
		cout << "Precision : 0%\n";

		Sleep(2000);
		return false;
	}

	
}

pair<int,int> CPU::AttackPlayer() 
{
	pair<int, int> coordinates = RandomizeCase();

	return coordinates;
}

void CPU::UpdateAttackBoard(pair<int, int>, bool playerIsTouched) 
{

}

