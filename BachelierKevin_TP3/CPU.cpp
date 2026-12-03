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
			m_instanceCPUBoardBoat.SetCase(randomLine, sizeBoat, 'B');
		}
	}
}

pair<bool, int> CPU::RandomizeCase()
{
	int randomLine = rand() % 10;
	int randomColumn = rand() % 10;

	int direction = rand() % 2;
	bool isHorizontal;

	direction == 0 ? isHorizontal = true : isHorizontal = false;

	return pair<bool, int>(isHorizontal, randomLine)

}