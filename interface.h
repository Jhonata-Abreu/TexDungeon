#ifndef INTERFACE_H
#define INTERFACE_H
#include <windows.h>
#include <stdbool.h>
#include"jogo.h"


// Funções de interface do menu e ranking
void mostrar_menu(void);
void mostrar_subMenu(void);
void mostrar_ranking(const char *txtRanking);
void salvarRanking(void);

// Funções para desenhar a masmorra e atualizar o campo de visão
void des_masmorra(COORD *pos,int localItem[][ALTURA][LARGURA + 1], int localArmadilha[][ALTURA][LARGURA + 1], int localVida[][ALTURA][LARGURA + 1], int *quant, jogador *py);
void atualizarVisao();
void ocultar_cur();
bool linhaVisao(int alvoX, int alvoY);
void trocarSala(int *salaAtual, COORD *pos);


#endif
