#ifndef ENTIDADES_H
#define ENTIDADES_H
#include <windows.h>
#define MAX_SALAS 4
#include"jogo.h"

// função para movimentar o personagem na masmorra
void mov(COORD *pos, int *continuarjogo, int *vit_der, int *quant, jogador *py);



#endif