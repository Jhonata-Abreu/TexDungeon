#ifndef ENTIDADES_H
#define ENTIDADES_H
#include <windows.h>
#define MAX_SALAS 4
#include"jogo.h"

// função para movimentar o personagem na masmorra
void mov(COORD *pos, int *continuarjogo, int *vit_der, int *quant);

int controleItem[MAX_SALAS][ALTURA][LARGURA + 1], controleArmadilha[MAX_SALAS][ALTURA][LARGURA  + 1], controleVida[MAX_SALAS][ALTURA][LARGURA + 1];
//Funcionamento:
/*
Vou colocar nos pontos que eu definir na matriz, se há algo usando "itens, armadilhas e localvida"

Exemplo: (Tem uma armadilha no ponto X = 8 e Y = 10 da sala 0), logo, armadilha[0][8][10] = 1

Quando a pessoa passar pela primeira vez nesse local, a variavel de controle que tem o mesmo ponto(vai ser inicializada ao inicio do programa)
vai ser alterada de 0 para 1. Com isso, se a pessoa passar novamente por aquele ponto, vai ser impresso que a armadilha já foi desativada
(ou que o item/poção já foi pego) 
*/



#endif