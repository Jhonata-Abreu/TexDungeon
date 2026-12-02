#ifndef INTERFACE_H
#define INTERFACE_H
#include <windows.h>
#include <stdbool.h>
#include"jogo.h"


// Funções de interface do menu e ranking
void mostrar_menu(void);
void mostrar_ranking(const char *txtRanking);

// Funções para desenhar a masmorra e atualizar o campo de visão
void des_masmorra(COORD *pos);
void atualizarVisao();
void preparar_console(void);
bool linhaVisao(int alvoX, int alvoY);
void trocarSala(int *salaAtual, COORD *pos);

void executar_partida(COORD *posicao);


#endif
