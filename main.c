#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"interface.h"
#include"entidades.h"
#include"jogo.h"

/*
    Comando para compilar no terminal(copiar e colar no terminal): gcc -std=c11 -Wall -Wextra -pedantic main.c interface.c entidades.c -o app.exe
    Comando para executar(copiar e colar no terminal):  
*/

jogador personagem;
int manterjogo, NumItem = -1, Ctrl, ganhar_perder = -1;
int itens[MAX_SALAS][30][50], armadilhas[MAX_SALAS][30][50], localvida[MAX_SALAS][30][50];
int controleItem[MAX_SALAS][30][50], controleArmadilha[MAX_SALAS][30][50], controleVida[MAX_SALAS][30][50];
char salvar;

//Definindo os pontos em que há itens, poções ou armadilhas.
void verificacao(){
    
    //////////////////////////////////////////////////SALA 1
    //Armadilhas

    armadilhas[0][25][27] = 1;
    controleArmadilha[0][25][27] = 1;

    armadilhas[0][25][26] = 1;
    controleArmadilha[0][25][26] = 1;

    armadilhas[0][19][27] = 1;
    controleArmadilha[0][19][27] = 1;

    armadilhas[0][19][26] = 1;
    controleArmadilha[0][19][26] = 1;

    armadilhas[0][22][1] = 1;
    controleArmadilha[0][22][1] = 1;

    armadilhas[0][7][7] = 1;
    controleArmadilha[0][7][7] = 1;

    armadilhas[0][12][34] = 1;
    controleArmadilha[0][12][34] = 1;

    armadilhas[0][14][14] = 1;
    controleArmadilha[0][14][14] = 1;

    armadilhas[0][23][42] = 1;
    controleArmadilha[0][23][42] = 1;

    armadilhas[0][7][46] = 1;
    controleArmadilha[0][7][46] = 1;

    armadilhas[0][27][16] = 1;
    controleArmadilha[0][27][16] = 1;

    armadilhas[0][15][3] = 1;
    controleArmadilha[0][15][3] = 1;
    
    //Poções
    localvida[0][1][5] = 1;
    controleVida[0][1][5] = 1;

    localvida[0][11][9] = 1;
    controleVida[0][11][9] = 1;

    localvida[0][6][44] = 1;
    controleVida[0][6][44] = 1;

    localvida[0][15][48] = 1;
    controleVida[0][15][48] = 1;

    localvida[0][13][3] = 1;
    controleVida[0][13][3] = 1;

    localvida[0][18][38] = 1;
    controleVida[0][18][38] = 1;
    
    localvida[0][22][27] = 1;
    controleVida[0][22][27] = 1;

    //Itens
    itens[0][5][22] = 1;
    controleItem[0][5][22] = 1;

    itens[0][4][41] = 1;
    controleItem[0][4][41] = 1;

    itens[0][8][22] = 1;
    controleItem[0][8][22] = 1;

    itens[0][11][34] = 1;
    controleItem[0][11][34] = 1;

    itens[0][20][5] = 1;
    controleItem[0][20][5] = 1;

    itens[0][28][1] = 1;
    controleItem[0][28][1] = 1;
    
    itens[0][28][48] = 1;
    controleItem[0][28][48] = 1;
    
    //////////////////////////////////////////////////SALA 2
    //Armadilhas
    armadilhas[1][3][24] = 1;
    controleArmadilha[1][3][24] = 1;

    armadilhas[1][3][26] = 1;
    controleArmadilha[1][3][26] = 1;

    armadilhas[1][7][39] = 1;
    controleArmadilha[1][7][39] = 1;

    armadilhas[1][7][40] = 1;
    controleArmadilha[1][7][40] = 1;

    armadilhas[1][10][8] = 1;
    controleArmadilha[1][10][8] = 1;

    armadilhas[1][12][24] = 1;
    controleArmadilha[1][12][24] = 1;

    armadilhas[1][19][25] = 1;
    controleArmadilha[1][19][25] = 1;

    armadilhas[1][20][44] = 1;
    controleArmadilha[1][20][44] = 1;

    armadilhas[1][22][4] = 1;
    controleArmadilha[1][22][4] = 1;

    armadilhas[1][28][6] = 1;
    controleArmadilha[1][28][6] = 1;
    

    //Poções
    localvida[1][4][45] = 1;
    controleVida[1][4][45] = 1;

    localvida[1][8][8] = 1;
    controleVida[1][8][8] = 1;

    localvida[1][17][32] = 1;
    controleVida[1][17][32] = 1;

    localvida[1][20][42] = 1;
    controleVida[1][20][42] = 1;

    localvida[1][20][8] = 1;
    controleVida[1][20][8] = 1;

    localvida[1][27][34] = 1;
    controleVida[1][27][34] = 1;

    //Itens
    itens[1][1][25] = 1;
    controleItem[1][1][25] = 1;

    itens[1][5][7] = 1;
    controleItem[1][5][7] = 1;

    itens[1][11][5] = 1;
    controleItem[1][11][5] = 1;

    itens[1][12][25] = 1;
    controleItem[1][12][25] = 1;

    itens[1][16][25] = 1;
    controleItem[1][16][25] = 1;

    itens[1][28][9] = 1;
    controleItem[1][28][9] = 1;
    
    //////////////////////////////////////////////////SALA 3
    //Armadilhas
    armadilhas[2][4][38] = 1;
    controleArmadilha[2][4][38] = 1;

    armadilhas[2][5][37] = 1;
    controleArmadilha[2][5][37] = 1;

    armadilhas[2][5][38] = 1;
    controleArmadilha[2][5][38] = 1;

    armadilhas[2][7][7] = 1;
    controleArmadilha[2][7][7] = 1;
 
    armadilhas[2][7][10] = 1;
    controleArmadilha[2][7][10] = 1;
 
    armadilhas[2][9][6] = 1;
    controleArmadilha[2][9][6] = 1;
 
    armadilhas[2][12][41] = 1;
    controleArmadilha[2][12][41] = 1;

    armadilhas[2][15][3] = 1;
    controleArmadilha[2][15][3] = 1;

    armadilhas[2][18][25] = 1;
    controleArmadilha[2][18][25] = 1;

    armadilhas[2][23][17] = 1;
    controleArmadilha[2][23][17] = 1;

    armadilhas[2][23][18] = 1;
    controleArmadilha[2][23][18] = 1;

    armadilhas[2][23][31] = 1;
    controleArmadilha[2][23][31] = 1;

    armadilhas[2][23][34] = 1;
    controleArmadilha[2][23][34] = 1;

    armadilhas[2][27][47] = 1;
    controleArmadilha[2][27][47] = 1;
    

    //Poções
    localvida[2][3][25] = 1;
    controleVida[2][3][25] = 1;

    localvida[2][8][1] = 1;
    controleVida[2][8][1] = 1;

    localvida[2][12][34] = 1;
    controleVida[2][12][34] = 1;

    localvida[2][8][25] = 1;
    controleVida[2][8][25] = 1;
 
    localvida[2][15][4] = 1;
    controleVida[2][15][4] = 1;
 
    localvida[2][21][37] = 1;
    controleVida[2][21][37] = 1;

    localvida[2][26][25] = 1;
    controleVida[2][26][25] = 1;

    localvida[2][27][2] = 1;
    controleVida[2][27][2] = 1;

    localvida[2][4][37] = 1;//Pegadinha
    controleVida[2][4][37] = 1;//Pegadinha

    //Itens
    itens[2][1][1] = 1;
    controleItem[2][1][1] = 1;

    itens[2][4][45] = 1;
    controleItem[2][4][45] = 1;

    itens[2][12][25] = 1;
    controleItem[2][12][25] = 1;

    itens[2][19][25] = 1;
    controleItem[2][19][25] = 1;

    itens[2][21][13] = 1;
    controleItem[2][21][13] = 1;

    itens[2][28][48] = 1;
    controleItem[2][28][48] = 1;
    
    //////////////////////////////////////////////////SALA 4
    //Armadilhas
    armadilhas[3][2][25] = 1;
    controleArmadilha[3][2][25] = 1;

    armadilhas[3][9][10] = 1;
    controleArmadilha[3][9][10] = 1;

    armadilhas[3][9][12] = 1;
    controleArmadilha[3][9][12] = 1;

    armadilhas[3][9][37] = 1;
    controleArmadilha[3][9][37] = 1;

    armadilhas[3][9][39] = 1;
    controleArmadilha[3][9][39] = 1;

    armadilhas[3][14][2] = 1;
    controleArmadilha[3][14][2] = 1;

    armadilhas[3][14][21] = 1;
    controleArmadilha[3][14][21] = 1;

    armadilhas[3][14][22] = 1;
    controleArmadilha[3][14][22] = 1;

    armadilhas[3][19][20] = 1;
    controleArmadilha[3][19][20] = 1;

    armadilhas[3][22][12] = 1;
    controleArmadilha[3][22][12] = 1;

    armadilhas[3][24][5] = 1;
    controleArmadilha[3][24][5] = 1;

    armadilhas[3][28][23] = 1;
    controleArmadilha[3][28][23] = 1;

    armadilhas[3][28][25] = 1;
    controleArmadilha[3][28][25] = 1;

    armadilhas[3][28][46] = 1;
    controleArmadilha[3][28][46] = 1;

    //Poções
    localvida[3][4][47] = 1;
    controleVida[3][4][47] = 1;

    localvida[3][5][24] = 1;
    controleVida[3][5][24] = 1;

    localvida[3][8][25] = 1;
    controleVida[3][8][25] = 1;

    localvida[3][14][3] = 1;
    controleVida[3][14][3] = 1;

    localvida[3][16][30] = 1;
    controleVida[3][16][30] = 1;

    localvida[3][22][19] = 1;
    controleVida[3][22][19] = 1;

    localvida[3][25][4] = 1;
    controleVida[3][25][4] = 1;

    localvida[3][26][43] = 1;
    controleVida[3][26][43] = 1;

    //Itens
    itens[3][1][1] = 1;
    controleItem[3][1][1] = 1;

    itens[3][5][26] = 1;
    controleItem[3][5][26] = 1;

    itens[3][9][4] = 1;
    controleItem[3][9][4] = 1;

    itens[3][16][19] = 1;
    controleItem[3][16][19] = 1;

    itens[3][19][23] = 1;
    controleItem[3][19][23] = 1;

    itens[3][28][24] = 1;
    controleItem[3][28][24] = 1;

}

int main()
{
    
    verificacao();
    SetConsoleOutputCP(65001); //Permite colocar os simbolos na matriz
    char matriz_pers[25][70] = { "Tocha", "Espada", "Capa", "Garfo", "Cajado", "Tampa de garrafa", "Pipa feita em 04/07/1791", "Bola", "Macaco hidraulico",
                                 "Desodorante de braço esquerdo", "Repimboca da parafuseta", "Omnitrix", "Cubo magico", "GTA IV", "Um Mecanimal de miniatura",
                                 "Livro do Stainbrunch", "Bicicleta do Moises", "Amolador de facas feitas aos Domingos",  "PC de Fortnite",
                                 "Escudo de Ankh", "Gume do infinito", "Mousepad da pixau", "Lapiseira de caneta", "Chapéu do Seu Madruga","Ponta de lança que eu fiz no Far Cry Primal"};
    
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
    
     // loop para menu de navegação
    do{
        mostrar_menu();
       
        
        if(scanf("%d", &opt) != 1 || opt > 4 || opt < 1){
            while(getchar() != '\n');
            continue;
        }

        if(opt == 1){
            // Lógica para iniciar nova partida
            manterjogo = 1;
            ocultar_cur();
            system("cls");
            while (manterjogo)
            {
                ////////////////////////////////////////////////////////////////////////////////////
                des_masmorra(salas[salaAtual].mapa, &pos);
                mov(&pos);
                Sleep(100);
                ////////////////////////////////////////////////////////////////////////////////////
            }
        }
                    // Lógica para iniciar nova partida
//                     ocultar_cur();
//                     system("cls");

//                     des_masmorra(salas[salaAtual].mapa, &pos);
//                     while (1)
//                     {
//                         COORD pos_Anterior = pos;
//                         int salaAnterior = salaAtual;
//                         mov(&pos);
//                         if (pos_Anterior.X !=  pos.X || pos_Anterior. Y != pos.Y || salaAnterior != salaAtual)
//                         {
//                             des_masmorra(salas[salaAtual].mapa, &pos);
//                         }
                    
                        
//                         Sleep(100);
//                     }
//                 }

        //opção 3 do menu, recarrega o jogo salvo
        if (opt == 2)
        {
            FILE* save;
            save = fopen("saves.txt", "r");
            if (save == NULL)
            {
                printf("erro ao abrir o save ou save inexistente\n");

            }

            while (fscanf(save, "%hd %hd %d %hd %hd %d %d %d %d %d", &pos.X, &pos.Y, &personagem.pontos, &personagem.posicao.X, &personagem.posicao.Y, &personagem.turno, &personagem.barravida, &personagem.bolsa.Pocao, &salaAtual, &NumItem) != EOF)
            {
                manterjogo = 1;
                ocultar_cur();
                system("cls");
                while (manterjogo)
                {
                    ////////////////////////////////////////////////////////////////////////////////////
                    des_masmorra(salas[salaAtual].mapa, &pos);
                    mov(&pos);
                    Sleep(100);
                    ////////////////////////////////////////////////////////////////////////////////////
                }
            }
            
            fclose(save);
            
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

        if (ganhar_perder == 0 || ganhar_perder == 1) {
            opt = 4;
        }
        
    }while(opt != 4);
    
    system("cls");
    personagem.pontos = (( ((NumItem + 1) * 40) - (personagem.turno/5) ) + (personagem.bolsa.Pocao * 20));
    
    if (ganhar_perder == 0) {
        printf("Você morreu, mais cuidado com as armadilhas\n");
        printf("Turnos jogados: %d\n", personagem.turno);
        printf("Itens coletados: %d\n", (NumItem + 1));
        printf("Pontos obtidos: %d", personagem.pontos);
        salvarRanking();
    
    } else if (ganhar_perder == 1) {
        
        int estrelas = 0;
        printf("Você chegou ao fim, meus parabens\n");
        printf("Turnos jogados: %d\n", personagem.turno);
        printf("Pontos obtidos: %d\n", personagem.pontos);
        printf("Itens coletados: %d\n", (NumItem + 1));
        printf("Estrelas obtidas:\n ");

        //Condições para ganhar estrelas
        if ((NumItem + 1) == 13) {
            estrelas++;
        }
        
        if (personagem.turno <= 2700) {
            estrelas++;
        }
        
        if (personagem.pontos >= 460) {
            //Se a pessoa pegar os 25 itens, ela fica com 1000 pontos, se chegar no fim antes dos 2700 turnos, consegue a ultima estrela. Pois precisa de 460 
            //Talvez alguns itens a menos, já que cada poção vale 20 pontos( Itens valem 40)
            estrelas++;
        }
        
        if (estrelas == 0) {
            printf("☆ ☆ ☆");
        } else {
            for (int i = 0; i < estrelas; i++) {
                printf("★ ");
            }
            
        }

        salvarRanking();
        
    }
    printf("\n");
    
    printf("\nJogo encerrado.\n");


    return 0;
}