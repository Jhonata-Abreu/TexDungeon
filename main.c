#include<stdio.h>
#include<stdlib.h>
#include"interface.h"
#include"entidades.h"
#include"jogo.h"

/*
    Comando para compilar no terminal(copiar e colar no terminal): gcc -std=c11 main.c interface.c entidades.c -o app.exe
    Comando para executar(copiar e colar no terminal): ./app.exe
*/


int main()
{
    int opt;
    char textRanking[50];

    mostrar_menu();
    // loop para menu de navegação
    do{
        if(scanf("%d", &opt) != 1){
            while(getchar() != '\n');
            printf("opcao invalida\n");
            continue;
        }

        if(opt == 1){
                    // Lógica para iniciar nova partida
                    ocultar_cur();
                    system("cls");

                    des_masmorra(salas[salaAtual].mapa, &pos);
                    while (1)
                    {
                        COORD pos_Anterior = pos;
                        int salaAnterior = salaAtual;
                        mov(&pos);
                        if (pos_Anterior.X !=  pos.X || pos_Anterior. Y != pos.Y || salaAnterior != salaAtual)
                        {
                            des_masmorra(salas[salaAtual].mapa, &pos);
                        }
                    
                        
                        Sleep(100);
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