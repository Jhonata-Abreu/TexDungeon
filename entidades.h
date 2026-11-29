#ifndef ENTIDADES_H
#define ENTIDADES_H
#include <windows.h>


// função para movimentar o personagem na masmorra
void mov(COORD *pos);


typedef struct {

    //O primeiro [] é a pontuação que o item vale, o segundo [] é a quantidade de itens que a pessoa tem.
    //teste para ver se funcionou
    int tocha[1][1];
    int espada;
    int capa;
    int pocao;
    int garfo;
    int cajado;
    int careta;
    int cubo_magico;
    int bola;
    int macaco_hidraulico;
    int diamante;
    int desodorante;
    int repimboca_da_parafuseta;
    int ;
    int cubo_magico;
    int cubo_magico;

};

typedef struct {
    
    COORD posicao;
    int barravida;
    int pontos;
    int turno

}jogador;
jogador personagem;

#endif