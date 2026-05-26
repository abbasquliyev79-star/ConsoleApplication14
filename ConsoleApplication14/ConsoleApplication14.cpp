#include <iostream>
#include <ctime>
#include <cstdlib>

using namespace std;

const int SIZE = 10;

void DrawRoom(int playerX, int playerY,
    int box1X, int box1Y,
    int box2X, int box2Y)
{
    system("cls");

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (i == playerY && j == playerX)
                cout << "P ";
            else if (i == box1Y && j == box1X)
                cout << "B ";
            else if (i == box2Y && j == box2X)
                cout << "B ";
            else if (i == 0 && j == 0)
                cout << "X ";
            else
                cout << ". ";
        }

        cout << endl;
    }
}

bool IsWin(int box1X, int box1Y, int box2X, int box2Y)
{
    return (box1X == 0 && box1Y == 0 &&
        box2X == 0 && box2Y == 0);
}

int main()
{
    srand(time(0));

    int playerX = SIZE - 1;
    int playerY = SIZE - 1;

    int box1X, box1Y;
    int box2X, box2Y;

    do
    {
        box1X = rand() % SIZE;
        box1Y = rand() % SIZE;

        box2X = rand() % SIZE;
        box2Y = rand() % SIZE;

    } while (
        (box1X == playerX && box1Y == playerY) ||
        (box2X == playerX && box2Y == playerY) ||
        (box1X == box2X && box1Y == box2Y) ||
        (box1X == 0 && box1Y == 0) ||
        (box2X == 0 && box2Y == 0)
        );

    char move;

    while (true)
    {
        DrawRoom(playerX, playerY,
            box1X, box1Y,
            box2X, box2Y);

        if (IsWin(box1X, box1Y, box2X, box2Y))
        {
            cout << "\nQazandiniz!\n";
            break;
        }

        cout << "\nHereket et (w,a,s,d): ";
        cin >> move;

        int newX = playerX;
        int newY = playerY;

        if (move == 'w')
            newY--;
        else if (move == 's')
            newY++;
        else if (move == 'a')
            newX--;
        else if (move == 'd')
            newX++;

        if (newX < 0 || newX >= SIZE ||
            newY < 0 || newY >= SIZE)
            continue;

        if (newX == box1X && newY == box1Y)
        {
            int pushX = box1X + (newX - playerX);
            int pushY = box1Y + (newY - playerY);

            if (pushX >= 0 && pushX < SIZE &&
                pushY >= 0 && pushY < SIZE &&
                !(pushX == box2X && pushY == box2Y))
            {
                box1X = pushX;
                box1Y = pushY;

                playerX = newX;
                playerY = newY;
            }
        }
        else if (newX == box2X && newY == box2Y)
        {
            int pushX = box2X + (newX - playerX);
            int pushY = box2Y + (newY - playerY);

            if (pushX >= 0 && pushX < SIZE &&
                pushY >= 0 && pushY < SIZE &&
                !(pushX == box1X && pushY == box1Y))
            {
                box2X = pushX;
                box2Y = pushY;

                playerX = newX;
                playerY = newY;
            }
        }
        else
        {
            playerX = newX;
            playerY = newY;
        }
    }
}