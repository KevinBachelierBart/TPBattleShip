#pragma once
#include <vector>
#include <list>

using std::pair;
using std::vector;
using std::list;

class BoardBoat
{
public :
	void Init();
	
	//Debug 
	void DebugPlaceBoats();
	void PrintPlacedBoats();
	void Print();

	void SetCase(int i, int j, char token);
	void WriteBoatLocation(int i1, int j1, int i2, int j2);
	bool IsValidCase(int iChecked, int jChecked);
	bool IsCaseOccupied(pair<int, int> pairOfCoordinates);

	//Variables
	bool m_isMergingOverBoat = false;
	bool m_allBoatsPlaced = false;

	//Only For UX
	bool m_UX_CantRotate = false;

	//LLM
	bool IsBoatPositionAvailable(int iStart, int jStart, int iEnd, int jEnd);

	//reset
	void Reset();

private:
	bool IsInsideBoard(int iChecked, int jChecked);
	

	//Tableau
	vector<vector<char>> m_boardBoat;
	//List des bateaux saved
	list<vector<pair<int, int>>> m_listBoatsSaved;
	

	
};

