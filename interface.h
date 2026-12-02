#ifndef INTERFACE_H
#define INTERFACE_H

#include "entidades.h"
#include "arquivo.h"

typedef struct {
    int dx, dy;
    bool sair, pocao, inventario;
} Comandos; // struct que representa os comandos do jogador, incluindo movimento (dx, dy), sair do jogo, usar poção e abrir inventário


// declaração das funções da interface do jogo, incluindo leitura de opções do menu, leitura de comandos do jogador, confirmação de salvar o jogo, exibição do inventário, ranking, ações e resultados da partida, além de funções para desenhar a masmorra e preparar o console
int ler_opcao_menu(void);
Comandos ler_comandos(void);
bool confirmar_save(void);
void mostrar_inventario(const inventario *bolsa, int quantidade);
void mostrar_ranking(const int pontos[], size_t quantidade);
void mostrar_acao(Acao acao);
void mostrar_resultado(const ResultadoPartida *resultado);
void des_masmorra(const COORD *posicao);
void preparar_console(void);

#endif
