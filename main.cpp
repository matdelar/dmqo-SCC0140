#include <stdio.h>
#include <iostream>
#include <thread>
#include <semaphore>
#include <cstdlib>
#include <ctime>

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
    // sorteia apenas entre as casas vazias, para sempre adicionar uma peça
    int empty[16];
    int count = 0;
    for (int i = 0; i < 16; i++)
        if (tab[i] == 0)
            empty[count++] = i;

    if (count > 0)
        tab[empty[rand() % count]] = 2;
}

// Retorna true se ainda existe alguma jogada possível
bool canMove()
{
    for (int i = 0; i < 16; i++)
    {
        if (tab[i] == 0)
            return true;
        if (i % 4 < 3 && tab[i] == tab[i + 1]) // vizinho à direita
            return true;
        if (i < 12 && tab[i] == tab[i + 4]) // vizinho abaixo
            return true;
    }
    return false;
}

bool reached2048()
{
    for (int i = 0; i < 16; i++)
        if (tab[i] >= 2048)
            return true;
    return false;
}

// Retorna true se o movimento alterou o tabuleiro
bool moveAll(int direction)
{
    int before[16];
    for (int i = 0; i < 16; i++)
        before[i] = tab[i];
    int beforeScore = score;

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

    bool changed = false;
    for (int i = 0; i < 16; i++)
        if (tab[i] != before[i])
            changed = true;

    // só atualiza o "desfazer" se a jogada foi válida
    if (changed)
    {
        for (int i = 0; i < 16; i++)
            undo[i] = before[i];
        undo_score = beforeScore;
    }
    return changed;
}

int main()
{
    srand(time(nullptr)); // partida diferente a cada execução

    addTile();
    addTile();

    // estado inicial também serve de "desfazer" (evita tabuleiro vazio ao apertar z no início)
    for (int i = 0; i < 16; i++)
        undo[i] = tab[i];

    char c = ' ';
    bool running = true;
    bool won = false;

    while (running)
    {
        clearScreen();
        drawTab();
        cout << "Last movement: " << c << " pontos: " << score << endl;

        if (!won && reached2048())
        {
            won = true;
            cout << "Parabens! Voce chegou a 2048! Pode continuar jogando." << endl;
        }

        if (!canMove())
        {
            cout << "Fim de jogo! Nao ha mais movimentos. Pontuacao final: " << score << endl;
            break;
        }

        if (!(cin >> c)) // fim da entrada (Ctrl+D): sai do jogo
            break;

        bool moved = false;

        switch (c)
        {
        case 'a':
            moved = moveAll(LEFT);
            break;

        case 'd':
            moved = moveAll(RIGHT);
            break;

        case 'w':
            moved = moveAll(UP);
            break;

        case 's':
            moved = moveAll(DOWN);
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

        // nova peça só aparece depois de um movimento que alterou o tabuleiro
        if (moved)
            addTile();
    }

    return 0;
}
