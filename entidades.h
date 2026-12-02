#ifndef ENTIDADES_H
#define ENTIDADES_H

#include <stdbool.h>
#include "jogo.h"

typedef enum {
    NENHUMA_ACAO,
    ITEM_COLETADO,
    ITEM_JA_COLETADO,
    INVENTARIO_CHEIO,
    POCAO_COLETADA,
    POCAO_JA_COLETADA,
    ARMADILHA_ATIVADA,
    VIDA_CHEIA,
    SEM_POCOES,
    POCAO_USADA
} Acao;

int calcular_pontuacao(int itens_coletados, int turnos, int pocoes);
int calcular_estrelas(int itens_coletados, int turnos, int pontos);
void inicializar_entidades(void);
bool tentar_mover(COORD *posicao, int dx, int dy);
Acao resolver_casa(const COORD *posicao);
Acao usar_pocao(void);

// 0 = ausente, 1 = disponível, 2 = coletado ou ativado.
extern int controleItem[MAX_SALAS][ALTURA][LARGURA];
extern int controleArmadilha[MAX_SALAS][ALTURA][LARGURA];
extern int controleVida[MAX_SALAS][ALTURA][LARGURA];

#endif
