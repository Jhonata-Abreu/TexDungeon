#ifndef ENTIDADES_H
#define ENTIDADES_H
#include <windows.h>
#define MAX_SALAS 4

// função para movimentar o personagem na masmorra
void mov(COORD *pos);


extern int itens[MAX_SALAS][30][50], armadilhas[MAX_SALAS][30][50], localvida[MAX_SALAS][30][50];
extern int controleItem[MAX_SALAS][30][50], controleArmadilha[MAX_SALAS][30][50], controleVida[MAX_SALAS][30][50];
//Funcionamento:
/*
Vou colocar nos pontos que eu definir na matriz, se há algo usando "itens, armadilhas e localvida"

Exemplo: (Tem uma armadilha no ponto X = 8 e Y = 10 da sala 0), logo, armadilha[0][8][10] = 1

Quando a pessoa passar pela primeira vez nesse local, a variavel de controle que tem o mesmo ponto(vai ser inicializada ao inicio do programa)
vai ser alterada de 0 para 1. Com isso, se a pessoa passar novamente por aquele ponto, vai ser impresso que a armadilha já foi desativada
(ou que o item/poção já foi pego) 
*/

/*
preciso que seja salvo

salaAtual
jogador personagem;
int NumItem

*/

#endif