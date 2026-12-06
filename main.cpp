#include <stdio.h>
#include <iostream>
#include <thread>
#include <semaphore>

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
int undo_score = 0;

binary_semaphore scoreSem(1); // semáforo inicializado em 1 (exclusão mútua)

void undo_move()
{
    for (int i = 0; i < 16; i++)
        tab[i] = undo[i];
    score = undo_score; // restaura os pontos
}

void copy_board()
{
    for (int i = 0; i < 16; i++)
        undo[i] = tab[i];
    undo_score = score; // salva os pontos antes do movimento
}

bool moveLine(int direction, int startIndex)
{
    int step = -direction; // sentido de leitura: da parede para o fundo
    int output[4] = {0, 0, 0, 0};
    int n = 0;           // próxima posição livre em output[]
    bool merged = false; // output[n-1] já é resultado de fusão?

    for (int i = 0; i < 4; i++)
    {
        int v = tab[startIndex + i * step];
        if (v == 0)
            continue;

        if (n > 0 && output[n - 1] == v && !merged)
        {
            output[n - 1] *= 2; // funde com a peça anterior

            // Região crítica protegida pelo semáforo
            scoreSem.acquire();
            score += output[n - 1];
            scoreSem.release();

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

void addTile()
{
    int newTilePos = rand() % 16;

    if (tab[newTilePos] == 0)
        tab[newTilePos] = 2;
}

void moveAll(int direction)
{
    copy_board();

    int starts[4];
    if (direction == LEFT)       { starts[0] = 0;  starts[1] = 4;  starts[2] = 8;  starts[3] = 12; }
    else if (direction == RIGHT) { starts[0] = 3;  starts[1] = 7;  starts[2] = 11; starts[3] = 15; }
    else if (direction == UP)    { starts[0] = 0;  starts[1] = 1;  starts[2] = 2;  starts[3] = 3;  }
    else                         { starts[0] = 12; starts[1] = 13; starts[2] = 14; starts[3] = 15; }

    thread threads[4];
    for (int i = 0; i < 4; i++)
    {
        threads[i] = thread(moveLine, direction, starts[i]);
    }

    for (int i = 0; i < 4; i++)
    {
        threads[i].join();
    }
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
            moveAll(LEFT);
            break;

        case 'd':
            moveAll(RIGHT);
            break;

        case 'w':
            moveAll(UP);
            break;

        case 's':
            moveAll(DOWN);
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
