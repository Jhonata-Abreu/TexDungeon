#include <windows.h>
#include <stdbool.h>
#include "interface.h"
#include "jogo.h"



// definição da masmorra como uma matriz global
Sala salas[2] =
{
    [0] = {
        .mapa = {
        "####..........######",
        "######.........#####",
        "##........##########", 
        "###......###########", 
        "#####...........####", 
        "#######........#####", 
        "........###........>", 
        "########...........#", 
        "####################", 
        "####################"
    }
    },

    [1] = {
        .mapa = {

            "###################",
            "<........#........#",
            "#.####...#...####.#",
            "#.................#",
            "#.###.#####.###...#",
            "#........#........#",
            "#.####...#...####.#",
            "+.................#",
            "#........#........#",
            "###################"

        }

    }
};

int salaAtual = 0;


// Função para movimentar o personagem na masmorra
void mov(COORD *pos)
{
    int n_posx = pos->X;
    int n_posy = pos->Y; 

    //trocarSala(pos); // Verifica se o jogador está em uma porta e troca de sala se necessário

    // Verifica se as teclas A, D, W ou S foram pressionadas e atualiza a posição do personagem
    if (GetAsyncKeyState('A') & 0x8000) n_posx--;
    if (GetAsyncKeyState('D') & 0x8000) n_posx++;
    if (GetAsyncKeyState('W') & 0x8000) n_posy--;
    if (GetAsyncKeyState('S') & 0x8000) n_posy++;
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) exit(0); // Sai do jogo se a tecla ESC for pressionada
    // Verifica se a nova posição está dentro dos limites da masmorra e não é uma parede
    if ( n_posx >= 0 && n_posx < 20 &&
    n_posy >= 0 && n_posy < 10 &&
    salas[salaAtual].mapa[n_posy][n_posx] != '#')
    {
        trocarSala(pos); // Verifica se o jogador está em uma porta e troca de sala se necessário
        pos->X = n_posx;
        pos->Y = n_posy;
    }
}