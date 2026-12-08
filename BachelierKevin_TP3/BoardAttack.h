#pragma once
#include <vector>
using std::vector;
using std::pair;

class BoardAttack
{
public:
	void Init();
	void Print();
	void SetCase(pair <int, int> Coordinates, char token);

private:
	vector<vector<char>> m_boardAttack;

	

};

