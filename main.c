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
int manterjogo, NumItem = 0, Ctrl;
int itens[MAX_SALAS][30][50], armadilhas[MAX_SALAS][30][50], localvida[MAX_SALAS][30][50];
int controleItem[MAX_SALAS][30][50], controleArmadilha[MAX_SALAS][30][50], controleVida[MAX_SALAS][30][50];
char salvar;

//Definindo os pontos em que há itens, poções ou armadilhas.
void verificacao(){
    //Armadilhas
    armadilhas[0][7][7] = 1;
    controleArmadilha[0][7][7] = 1;
    

    //Poções
    localvida[0][1][5] = 1;
    controleVida[0][1][5] = 1;

    //Itens
    itens[0][5][22] = 1;
    controleItem[0][5][22] = 2;

    itens[0][4][41] = 1;
    controleItem[0][4][41] = 2;
}

int main()
{
    
    verificacao();
    SetConsoleOutputCP(65001); //Permite colocar os simbolos na matriz
    char matriz_pers[24][70] = { "Tocha", "Espada", "Capa", "Garfo", "Cajado", "Tampa_de_garrafa", "Pipa feita em 04/07/1791", "Bola", "Macaco_hidraulico",
                                 "Desodorante", "Repimboca_da_parafuseta", "Omnitrix", "Cubo magico", "GTA IV", "Um Mecanimal de miniatura",
                                 "Livro do Stainbrunch", "Bicicleta do Moises", "Amolador de facas feitas aos Domingos",  "Diamante",
                                 "Escudo", "Flexa", "Mousepad da pixau", "Lapiseira de caneta", "Ponta de lança que eu fiz no Far Cry Primal"};
    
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

            while (fscanf(save, "%d %d %d %d %d %d %d %d %d", &pos.X, &pos.Y, &personagem.pontos, &personagem.posicao, &personagem.turno, &personagem.barravida, &personagem.bolsa.Pocao, &salaAtual, &NumItem) != EOF)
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
<<<<<<< Updated upstream
                }
            if(opt == 1){
                mostrar_menu();
                continue;
=======
                }            
        }

        if (ganhar_perder == 0 || ganhar_perder == 1) {
            opt = 4;
        }
        
    }while(opt != 4);
    
    system("cls");
    personagem.pontos = (( ((NumItem + 1) * 40) - (personagem.turno/5) ) + (personagem.bolsa.Pocao * 20));
    int pontos;
    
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
        salvarRanking();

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
>>>>>>> Stashed changes
            }
            
        }
    }while(opt != 4);
    printf("Jogo encerrado.\n");

    return 0;
}