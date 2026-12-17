#include "Player.h"
#include <iostream>
#include "conio.h"

using std::cout;
using std::cin;
using std::endl;

#pragma region BoardLogic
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

void Player::PrintAttackBoard() 
{
    m_instanceBoardAttack.Print();
}

void Player::PrintBoatsBoard()
{
    m_instanceBoardBoat.Print();
}

void Player::MoveBoats() 
{
    //DEBUG TO DELETE
    bool debugActive = false;
    if (debugActive) 
    {
        m_instanceBoardBoat.DebugPlaceBoats();

        for (int i = 0;i < 5;i++)
        {
            m_maxHitNumber += m_BoatsArray[i];
        }
        return;
    }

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

        m_boatPlaced = false;
        m_isBoatVertical = false;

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
                    if (!m_isBoatVertical)
                    {
                        projectedI++;
                        dirI = 1;
                    }
                    else
                    {
                        projectedI += m_BoatsArray[boat];
                        dirI = 1;
                    }
                }
                if (c == 'd')
                {
                    if (!m_isBoatVertical) 
                    {
                        projectedJ += m_BoatsArray[boat];
                        dirJ = 1;
                    }
                    else 
                    {
                        projectedJ++;
                        dirJ = 1;
                    }
                }
                
                if (c == 'r')
                {
                    //cout << "Tu as presse R" << endl;
                    //cout << "Ton bateau #" << boat + 1 << " mesure " << m_BoatsArray[boat] << " blocs" << endl;

                    Rotate(boat);
                    if(m_instanceBoardBoat.m_UX_CantRotate)
                    {
                        system("cls");
                        m_instanceBoardBoat.Print();
                        cout << "OOOOOOOOOOOOOOOO";
                        system("pause");
                    }
                }
                
                if (m_instanceBoardBoat.IsValidCase(projectedI, projectedJ))
                {
                    MoveBoatInsideBoard(boat, dirI, dirJ);
                }
                
                if (c == 'o')
                {
                    //Ca me soule ca marche mais je l ai pas fait entierement tout seul.
                    //J avais des bugs et le LLM a fixe les soucis 
                    int iEnd = m_boatI;
                    int jEnd = m_boatJ;

                    if (m_isBoatVertical)
                    {
                        iEnd += m_BoatsArray[boat] - 1;
                    }
                    else
                    {
                        jEnd += m_BoatsArray[boat] - 1;
                    }

                    if (m_instanceBoardBoat.IsBoatPositionAvailable(m_boatI, m_boatJ, iEnd, jEnd))
                    {
                        cout << "Placement valide !" << endl;

                        m_instanceBoardBoat.WriteBoatLocation(m_boatI, m_boatJ, iEnd, jEnd);

                        m_boatPlaced = true;

                        m_boatI = 0;
                        m_boatJ = 0;
                    }
                    else
                    {
                        cout << "Impossible ! Un bateau occupe deja cette position." << endl;
                        m_instanceBoardBoat.m_isMergingOverBoat = true;
                        system("cls");
                        m_instanceBoardBoat.Print();
                    }

                }
            }
        }
    }
    for (int i = 0;i < 5;i++)
    {
        m_maxHitNumber += m_BoatsArray[i];
    }

    m_instanceBoardBoat.m_allBoatsPlaced = true;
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
    // Degage l'ancienne position
    for (int i = 0; i < m_BoatsArray[currentPlacingBoat]; i++)
    {
        if (m_isBoatVertical) 
        {
            m_instanceBoardBoat.SetCase(m_boatI + i, m_boatJ, '~');
        }  
        else
        {
            m_instanceBoardBoat.SetCase(m_boatI, m_boatJ + i, '~');
        } 
    }

    m_boatI += dirI;
    m_boatJ += dirJ;

    //Refais le bateau selon son pivot   
    for (int sizeBoat = 0; sizeBoat < m_BoatsArray[currentPlacingBoat]; sizeBoat++)
    {
        if (m_isBoatVertical)
        {
            m_instanceBoardBoat.SetCase(m_boatI + sizeBoat, m_boatJ, 'B');
        }
        else
        {
            m_instanceBoardBoat.SetCase(m_boatI, m_boatJ + sizeBoat, 'B');
        }
    }

    system("cls");

    m_instanceBoardBoat.PrintPlacedBoats();
    m_instanceBoardBoat.Print();
}

void Player::Rotate(int currentBoat)
{
    // Si le bateau est horizontal, on le met vertical
    if (!m_isBoatVertical)
    {
        bool isCasesValid = m_instanceBoardBoat.IsValidCase(m_boatI + (m_BoatsArray[currentBoat] - 1), m_boatJ );

        if (!isCasesValid) 
        {
            cout << "IMPOSSIBLE DE PASSER VERTICAL" << endl;
            m_instanceBoardBoat.m_UX_CantRotate = true;
            return;//Quitte la fonction puisque tu peux rien faire
        }

        //Supprime chaque case du bateau horizontal
        for (int previousRotateCase = 0; previousRotateCase < m_BoatsArray[currentBoat]; previousRotateCase++)
        {
            m_instanceBoardBoat.SetCase(m_boatI, m_boatJ + previousRotateCase, '~');
        }

        //Ajoute un B vertical a chaque case de la longueur de ton bateau
        for (int newCaseToAdd = 0; newCaseToAdd < m_BoatsArray[currentBoat]; newCaseToAdd++)
        {
            m_instanceBoardBoat.SetCase(m_boatI + newCaseToAdd, m_boatJ, 'B');
        }
        
        m_isBoatVertical = true;
        
    }
    else //Si tu es vertical en ce moment et que tu presses R 
    {
        bool isCasesValid = m_instanceBoardBoat.IsValidCase(m_boatI, m_boatJ + (m_BoatsArray[currentBoat] - 1));

        if (!isCasesValid)
        {
            cout << "IMPOSSIBLE DE PASSER HORIZONTAL" << endl;
            return;//Quitte la fonction puisque tu peux rien faire
        }

        //Supprime chaque case du bateau vertical
        for (int previousRotateCase = 0; previousRotateCase < m_BoatsArray[currentBoat]; previousRotateCase++)
        {
            m_instanceBoardBoat.SetCase(m_boatI + previousRotateCase, m_boatJ, '~');
        }

        //Ajoute un B Horizontal a chaque case de la longueur de ton bateau
        for (int newCaseToAdd = 0; newCaseToAdd < m_BoatsArray[currentBoat]; newCaseToAdd++)
        {
            m_instanceBoardBoat.SetCase(m_boatI, m_boatJ + newCaseToAdd, 'B');
        }

        m_isBoatVertical = false;
    }

    system("cls");
    m_instanceBoardBoat.Print();
}

#pragma endregion

#pragma region SHOOT BEHAVIOR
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
        cout << "\033[38;5;46m";
        cout << "+--------------------------------------+" << endl;
        cout << "|    Choisis une coordonnee de tir     |" << endl;
        cout << "|             Exemple : B4             |" << endl;
        cout << "+--------------------------------------+" << endl;
        cout << "\033[0m";
        m_instanceBoardAttack.Print();
        m_instanceBoardBoat.Print();
        
        cin >> m_coordinateAttack;

        CoordinateLine = std::toupper(m_coordinateAttack[0]) - 'A';//Tranforme la minuscule si le cas en MAJ - string A et ca renvoie un int
        CoordinateColumn = m_coordinateAttack[1] - '0'; 

    } while ((CoordinateLine < 0 || CoordinateLine >=10) || (CoordinateColumn <0 || CoordinateColumn >=10));
    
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

bool Player::IsTouched(pair<int, int> pairOfCoordinates) //player has been touched
{
    if (m_instanceBoardBoat.IsCaseOccupied(pairOfCoordinates)) 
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

        WriteShotInBoardBoat(pairOfCoordinates, 'X');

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
        
        WriteShotInBoardBoat(pairOfCoordinates, 'O');
        
        Sleep(1000);
        
        return false;
    }
}

void Player::WriteShotInBoardBoat(pair <int, int> Coordinates, char token)
{
    m_instanceBoardBoat.SetCase(Coordinates.first,Coordinates.second, token);
}

bool Player::IsCaseBusy(pair<int, int> pairOfCoordinates)
{
    return m_instanceBoardAttack.IsCaseOccupied(pairOfCoordinates);
}

void Player::HitCounter() 
{
    m_maxHitNumber--;
}

#pragma endregion

bool Player::IsDead()
{
    if (m_maxHitNumber == 0)
    {
        return true;
    }

    return false;
}

#pragma region EFFECT
void Player::EffectSendingMissile(pair<int, int> attackTarget)
{
    for (int i = 0; i < 25; i++)
    {
        system("cls");

        cout << "\n\n\n";
        cout << string(i, ' ') << "       /\\\n";
        cout << string(i, ' ') << "      |  |\n";
        cout << string(i, ' ') << "      |  |=======>\n";
        cout << string(i, ' ') << "      |__|\n";
        cout << string(i, ' ') << "       \\/\n";

        cout << "\n\nTarget : ["
            << attackTarget.first << ";"
            << attackTarget.second << "]";

        Sleep(50);

        system("cls");
    }
}

void  Player::EffectRecevingMissile(pair<int, int> CPUAttackCoordinates)
{
    
    for (int i = 0; i < 10; i++)
    {
        system("cls");
        /*if (i == 0)
        {
            cout << "=====TIR SUR [" << CPUAttackCoordinates.first << ";" << CPUAttackCoordinates.second << "]=====" << endl;

            system("pause");
        }*/
            
        cout << "\033[38;5;196m";

        for (int j = 0; j < i; j++)
        {
            cout << endl;
        }

        cout << "  /\\  " << endl;
        cout << " |##| " << endl;
        cout << " |##| " << endl;
        cout << "  \\/  " << endl;

        cout << "\033[0m";

        Sleep(50);
    }

    system("cls");
}
#pragma endregion


void Player::ResetPlayer()
{
    m_boatPlaced = false;
    m_boatI = 0;
    m_boatJ = 0;
    m_isBoatVertical = false;

    m_instanceBoardAttack.Reset();
    m_instanceBoardBoat.Reset();
}




