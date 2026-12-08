#include "CPU.h"

void CPU::InitCPUBoard()
{
	m_instanceCPUBoardBoat.Init();
	m_instanceCPUBoardAttack.Init();
}

void CPU::PlaceCPUBoats() 
{
	for (int boat = 0; boat < 5; boat++) 
	{
		for (int sizeBoat = 0; sizeBoat < m_BoatsArray[boat]; sizeBoat++)
		{
				m_instanceCPUBoardBoat.SetCase(boat, sizeBoat, 'B');
		}
		//RANDOMIZE
		//if (RandomizeDirection())//horizontal 
		//{
		//	for (int sizeBoat = 0; sizeBoat < m_BoatsArray[boat]; sizeBoat++)
		//	{
		//		pair<int, int> randomLine = RandomizeCase();
		//		m_instanceCPUBoardBoat.SetCase(randomLine.first, sizeBoat, 'B');
		//	}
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


