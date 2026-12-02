#ifndef JOGO_H
#define JOGO_H
#include <windows.h>
#define MAX_SALAS 4
#define ALTURA 30
#define LARGURA 50
#define MAX_ITENS 25
#define MAX_VIDA 7


typedef struct
{
    char mapa[ALTURA][LARGURA + 1];
    
}Sala; // struct que representa uma sala do jogo, contendo o mapa da sala

typedef struct {

    int Pocao;
    char item[MAX_ITENS][70];

}inventario; // struct que representa o inventário do jogador, contendo a quantidade de poções e os itens coletados

typedef struct {
    
    COORD posicao;
    int barravida, pontos, turno;
    inventario bolsa;

}jogador; // struct que representa o jogador, contendo sua posição, barra de vida, pontos, turno e inventário


extern Sala salas[MAX_SALAS]; // armazena as salas do jogo
extern int salaAtual;
extern char campo_visao[ALTURA][LARGURA + 1]; // representa o campo de visão do jogador
extern COORD pos; // armazena a posição atual do jogador
extern int manterjogo; // indica se o jogo deve continuar ou não
extern jogador personagem; // armazena as informações do jogador, incluindo posição, barra de vida, pontos, turno e inventário
extern int NumItem, ganhar_perder; // NumItem: armazena o número de itens coletados pelo jogador, ganhar_perder: indica se o jogador ganhou ou perdeu a partida


#endif
