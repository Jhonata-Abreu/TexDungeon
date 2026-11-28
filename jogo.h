#ifndef JOGO_H
#define JOGO_H
#include <windows.h>

typedef struct
{
    char mapa[10][21];
    
}Sala;
// Declaração da masmorra e campo de visão
extern Sala salas[2];
extern int salaAtual;
extern char campo_visao[10][21];
extern COORD pos;

#endif