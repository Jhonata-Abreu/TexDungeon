#ifndef ENTIDADES_H
#define ENTIDADES_H

#include "jogo.h"

// Função para movimentar o personagem na masmorra.
void mov(COORD *pos);

// 0 = ausente, 1 = disponível, 2 = coletado ou ativado.
extern int controleItem[MAX_SALAS][ALTURA][LARGURA];
extern int controleArmadilha[MAX_SALAS][ALTURA][LARGURA];
extern int controleVida[MAX_SALAS][ALTURA][LARGURA];

#endif
