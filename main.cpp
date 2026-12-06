#include <stdio.h>
#include <iostream>
#include <thread>

#define UP -4
#define DOWN 4
#define RIGHT 1
#define LEFT -1

using namespace std;

int tab[16] = {
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0};

int undo[16] = {
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0};

int score = 0;

void undo_move()
{
    for (int i = 0; i < 16; i++)
        tab[i] = undo[i];
}

void copy_board()
{
    for (int i = 0; i < 16; i++)
        undo[i] = tab[i];
}

bool move(int direction, int startIndex)
{
    int step = -direction; // sentido de leitura: da parede para o fundo
    int output[4] = {0, 0, 0, 0};
    int n = 0;           // próxima posição livre em saida[]
    bool merged = false; // saida[n-1] já é resultado de fusão?

    for (int i = 0; i < 4; i++)
    {
        int v = tab[startIndex + i * step];
        if (v == 0)
            continue;

        if (n > 0 && output[n - 1] == v && !merged)
        {
            output[n - 1] *= 2; // funde com a peça anterior
            score += output[n - 1];
            merged = true; // impede fusão em cadeia (2,2,4 -> 4,4 e não 8)
        }
        else
        {
            output[n++] = v; // só desliza
            merged = false;
        }
    }

    bool hasChanged = false;
    for (int i = 0; i < 4; i++)
    {
        int idx = startIndex + i * step;
        if (tab[idx] != output[i])
            hasChanged = true;
        tab[idx] = output[i];
    }
    return hasChanged;
}

char move_dir = ' ';

void clearScreen()
{
    cout << "\033[2J\033[H"; // limpa tudo e move o cursor para (1,1)
}

void drawTab()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            int n = tab[i * 4 + j];
            if (n == 0)
            {
                printf("      ");
                continue;
            }
            printf("|%4d|", tab[i * 4 + j]);
        }
        printf("\n------------------------\n");
        printf("\n");
    }
}

void addTile(){
    int newTilePos = rand()%16;

    if(tab[newTilePos] == 0 ) 
        tab[newTilePos] = 2;
}

int main()
{
    addTile();
    addTile();

    char c = ' ';
    bool running = true;

    while (running)
    {
        clearScreen();
        drawTab();
        cout << "Last movement: " << c << " pontos: " << score << endl;

        cin >> c;

        switch (c)
        {
        case 'a':
            copy_board();
            move(LEFT, 0);
            move(LEFT, 4);
            move(LEFT, 8);
            move(LEFT, 12);
            break;

        case 'd':
            copy_board();
            move(RIGHT, 3);
            move(RIGHT, 7);
            move(RIGHT, 11);
            move(RIGHT, 15);
            break;

        case 'w':
            copy_board();
            move(UP, 0);
            move(UP, 1);
            move(UP, 2);
            move(UP, 3);
            break;

        case 's':
            copy_board();
            move(DOWN, 12);
            move(DOWN, 13);
            move(DOWN, 14);
            move(DOWN, 15);
            break;
        case 'z':
            undo_move();
            break;
        case 'q':
            running = false;
            break;

        default:
            break;
        }

        addTile();
    }

    return 0;
}