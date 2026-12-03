#ifndef JOGO_H
#define JOGO_H
#include <windows.h>
#define MAX_SALAS 4
#define ALTURA 30
#define LARGURA 50

typedef struct
{
    char mapa[ALTURA][LARGURA + 1];
    
}Sala; //Definição da struct das salas

typedef struct {

    int Pocao;
    char item[24][70];

}inventario;

typedef struct {
    
    COORD posicao;
    int barravida, pontos, turno;
    inventario bolsa;

}jogador;

// Declaração da masmorra e campo de visão
extern Sala salas[MAX_SALAS];// Declaração do vetor de struct
extern int salaAtual;
extern char campo_visao[ALTURA][LARGURA + 1];
extern COORD pos;
extern int manterjogo;
extern jogador personagem;
extern int NumItem, Ctrl, ganhar_perder;



#endif