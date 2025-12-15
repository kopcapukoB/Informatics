#include <iostream>

using namespace std;

struct Board
{
    int pos = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    }
    bool queue = true;
    int moves = 0;
    bool GameOver = false;
}

int main()
{
    int a;
    while(!Board->GameOver){
        cin >> a;
        if(a == 2){
            GameOver = true;
        }
    }
}
