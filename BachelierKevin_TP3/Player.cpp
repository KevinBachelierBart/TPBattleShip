#include "Player.h"
#include <iostream>
#include "conio.h"

using std::cout;
using std::cin;
using std::endl;

void Player::InitPlayerBoard() 
{
	m_instanceBoardBoat.Init();
	m_instanceBoardAttack.Init();
}

void Player::PrintBoards() 
{
	m_instanceBoardAttack.Print();
	m_instanceBoardBoat.Print();
}

void Player::PlaceBoats() 
{
    system("cls");
	//----------------------------------------------------------------------------------------
	cout << "\033[36m"; cout << "****** Tu es actuellement dans Player::PlaceBoats() ********"; cout << "\033[0m"; cout << "" << endl;
	//----------------------------------------------------------------------------------------
    m_instanceBoardBoat.Print();

    for (int boat = 0; boat < 5; boat++)//Boucle permettant le decompte des bateaux 
    {
        //Creer un bateau de x taille sur le board a (0;0)
        for (int sizeBoat = 0; sizeBoat < m_BoatsArray[boat]; sizeBoat++) 
        {
            m_instanceBoardBoat.SetCase(0, sizeBoat, 'B');
        }
        system("cls");
        m_instanceBoardBoat.Print();

        cout << "Deplace ton bateau B #" << boat+1 
        << " avec WASD puis presse 'o' lorsque tu as fini" << endl;
        cout << "~ = Case libre" << endl;
        cout << "B = Bateau" << endl;

        m_boatPlaced = false;
        while (!m_boatPlaced)
        {
            int dirI = 0;
            int dirJ = 0;
            int projectedI = m_boatI;
            int projectedJ = m_boatJ;

            if (_kbhit()) // _kbhit() = detecte s'il y a une touche appuyee sur le clavier
            {
                char c = _getch();


                if (c == 'w')
                {
                    projectedI--;
                    dirI = -1;

                  
                }
                if (c == 'a')
                {
                    projectedJ--;
                    dirJ = -1;

               
                }
                if (c == 's')
                {
                    projectedI++;
                    dirI = 1;

               
                }
                if (c == 'd')
                {
                    projectedJ += m_BoatsArray[boat];
                    dirJ = 1;

                }
                
                if (c == 'r')
                {
                    cout << "Tu as presse R" << endl;
                    cout << "Ton bateau #" << boat + 1 << " mesure " << m_BoatsArray[boat] <<" blocs" << endl;
                    

                    Rotate(boat);
                    system("pause");
                }


                if (m_instanceBoardBoat.IsValidCase(projectedI, projectedJ))
                {
                    MoveBoatInsideBoard(boat, dirI, dirJ);
                }

                if (c == 'o')
                {
                    //Bateau placed
                    m_boatPlaced = true;
                    m_instanceBoardBoat.WriteBoatLocation(m_boatI, m_boatJ, m_boatI, m_boatJ + m_BoatsArray[boat] - 1);
                    m_boatI = 0;
                    m_boatJ = 0;

                }
            }
        }
    }
    system("cls");
    cout << "\033[36m";
    cout << "========================================" << endl;
    cout << "       TOUS TES BATEAUX SONT PLACES !   " << endl;
    cout << "            MAINTENANT ON JOUE !        " << endl;
    cout << "========================================" << endl;
    cout << "\033[0m";
}

void Player::MoveBoatInsideBoard(int currentPlacingBoat, int dirI, int dirJ)
{
    for (int sizeBoat = 0; sizeBoat < m_BoatsArray[currentPlacingBoat]; sizeBoat++)
    {
        m_instanceBoardBoat.SetCase(m_boatI, m_boatJ + sizeBoat, '~');
        //On met une vague sur chaque case du bateau
    }

    m_boatI += dirI;
    m_boatJ += dirJ;

    for (int sizeBoat = 0; sizeBoat < m_BoatsArray[currentPlacingBoat]; sizeBoat++)
    {
        m_instanceBoardBoat.SetCase(m_boatI, m_boatJ + sizeBoat, 'B');
        //On met un B sur chaque case du bateau
    }

    system("cls");

    m_instanceBoardBoat.PrintPlacedBoats();
    m_instanceBoardBoat.Print();
}

void Player::Rotate(int currentBoat)
{
    bool isCasesValid = m_instanceBoardBoat.IsValidCase(m_boatI + (m_BoatsArray[currentBoat] - 1), m_boatJ );
    
    if (isCasesValid) 
    {
        cout << "OUI les cases sont  valides" << endl;
        cout << "Et les cases validees sont I=" << m_boatI + (m_BoatsArray[currentBoat] - 1) << " et J=" << m_boatJ <<endl;

        //Supprime chaque case du bateau
        for (int previousRotateCase = 0; previousRotateCase < m_BoatsArray[currentBoat]; previousRotateCase++)
        {
            m_instanceBoardBoat.SetCase(m_boatI, m_boatJ + previousRotateCase, '~');
        }

        //Ajoute un B vertical
        for (int newCaseToAdd = 0; newCaseToAdd < m_BoatsArray[currentBoat]; newCaseToAdd++)
        {
            m_instanceBoardBoat.SetCase(m_boatI + newCaseToAdd, m_boatJ, 'B');
        }

        system("cls");
        m_instanceBoardBoat.Print();
    }
    else 
    {
        cout << "Non les cases sont pas valides" << endl;
    }
}

pair<int,int> Player::Attack()
{
    //----------------------------------------------------------------------------------------
    cout << "\033[36m"; cout << "****** Tu es actuellement dans Player::Attack() ********"; cout << "\033[0m"; cout << "" << endl;
    //----------------------------------------------------------------------------------------

    int CoordinateLine = -1;
    int CoordinateColumn;
    do 
    {
        system("cls");
        m_instanceBoardAttack.Print();

        cout << "+--------------------------------------+" << endl;
        cout << "|    Choisis une coordonnee de tir     |" << endl;
        cout << "|             Exemple : B4             |" << endl;
        cout << "+--------------------------------------+" << endl;
        cin >> m_coordinateAttack;

        CoordinateLine = std::toupper(m_coordinateAttack[0]) - 'A';//Tranforme la minuscule si le cas en MAJ - string A et ca renvoie un int
        CoordinateColumn = m_coordinateAttack[1] - '0'; 

    } while ((CoordinateLine < 0 || CoordinateLine >10) && (CoordinateColumn <0 || CoordinateColumn >10));
    
    return pair<int, int>(CoordinateLine, CoordinateColumn);

}

bool Player::CheckShootValid(int Line, int Column)
{
    return true;
}

void Player::WriteShotInBoardAttack(pair <int, int> Coordinates, char token)
{
    m_instanceBoardAttack.SetCase(Coordinates, token);
}

bool Player::IsTouched(pair<int, int> pairOfCoordinates) 
{
    if (m_instanceBoardBoat.IsCaseOccupied(pairOfCoordinates)) 
    {
        cout << "================================" << endl;
        cout << "       !!! WARNING !!!" << endl;
        cout << "       !!!  GOT IT !!!" << endl;
        cout << "================================" << endl;

        WriteShotInBoardBoat(pairOfCoordinates, 'X');
        m_instanceBoardBoat.Print();
        return true;
    }
    else 
    {
        cout << "Rate face de fion" << endl;
        
        WriteShotInBoardBoat(pairOfCoordinates, 'O');
        m_instanceBoardBoat.Print();
        return false;
    }
}

void Player::WriteShotInBoardBoat(pair <int, int> Coordinates, char token)
{
    m_instanceBoardBoat.SetCase(Coordinates.first,Coordinates.second, token);
}


