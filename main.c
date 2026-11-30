#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"interface.h"
#include"entidades.h"
#include"jogo.h"

/*
    Comando para compilar no terminal(copiar e colar no terminal): gcc -std=c11 main.c interface.c entidades.c -o app.exe
    Comando para executar(copiar e colar no terminal): ./app.exe
*/

jogador personagem;
int manterJogo;

//Definindo os pontos em que há itens, poções ou armadilhas.
void verificacao(){
    //Armadilhas
    armadilhas[0][7][7] = 1;
    controleArmadilha[0][7][7] = 1;
    

    //Poções
    localvida[0][1][5] = 1;
    controleVida[0][1][5] = 1;

    //Itens
}

int main()
{
    
    verificacao();
    SetConsoleOutputCP(65001); //Permite colocar os simbolos na matriz
    char matriz_pers[24][70] = { "Tocha", "Espada", "Capa", "Garfo", "Cajado", "Tampa_de_garrafa", "Pipa feita em 04/07/1791", "Bola", "Macaco_hidraulico", "Diamante",
                                 "Desodorante", "Repimboca_da_parafuseta", "Omnitrix", "Cubo magico", "Ponta de lança que eu fiz no Far Cry Primal",
                                 "GTA IV", "Um Mecanimal de miniatura", "Livro do Stainbrunch", "Bicicleta do Moises", 
                                 "Amolador de facas feitas aos Domingos", "Escudo", "Flexa", "Mousepad da pixau", "Lapiseira de caneta"};
    
    //Inicializa o jogador
    personagem.barravida = 7;
    personagem.turno = 0;
    personagem.pontos = 0;
    personagem.bolsa.Pocao = 0;
    for (int i = 0; i < 24; i++) {
        strcpy(personagem.bolsa.item[i], matriz_pers[i]);
    }
    

    int opt;
    char textRanking[50];

    do{
        mostrar_menu();
        // loop para menu de navegação
        
        if(scanf("%d", &opt) != 1 || opt > 4 || opt < 1){
            while(getchar() != '\n');
            printf("\nopcao invalida: Digite novamnte\n\n");
            continue;
        }

        if(opt == 1){
            // Lógica para iniciar nova partida
            manterJogo = 1;
            ocultar_cur();
            system("cls");
            while (manterJogo)
            {
                ////////////////////////////////////////////////////////////////////////////////////
                des_masmorra(salas[salaAtual].mapa, &pos);
                mov(&pos);
                Sleep(100);
                ////////////////////////////////////////////////////////////////////////////////////
            }
        }


        // opção 3 do menu, mostra o ranking e o submenu
        if(opt == 3){
            mostrar_ranking(textRanking); // Chama a função mostrar_ranking com um parametro string
            mostrar_subMenu();
            if(scanf("%d", &opt) != 1){
                while(getchar() != '\n');
                printf("opcao invalida\n");
                }
            if(opt == 1){
                mostrar_menu();
                continue;
            }
            
        }
    }while(opt != 4);
    printf("Jogo encerrado.\n");

    return 0;
}