#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#ifdef _WIN32
   #include <windows.h>
   #define dormir(ms) Sleep(ms)
  #else 
    #include <unistd.h>
    #define  dormir(ms) usleep((ms) * 1000)
#endif
#define MAX 50
#define MAX2 256

struct retirada{
  float valorSai;
  int  motivo, motivo2, motivo3, motivo4;
  char descricao[100], descricao2[100], descricao3[100];
  char funcao[];
};

struct user{
  float valorEnt;
  char nomeuser[MAX];
  
};
struct add{
      float valorAdicionado;
      char funcao[];
};

struct user usuario;
struct add adicionar[MAX];
struct retirada historico[MAX];
int quantidade = 1;
int quantidade2 = 1;
int contagem= 0;


char* executar_com_timestamp(char*buffer, size_t tamanhobuffer);
void quantoPossuo(FILE*arq, char line[][MAX2], char noment[MAX]);
float retirada(FILE*arq2, char line2[][MAX2], char noment2[MAX]);
void gastos(FILE*RET, FILE*ADD);
float adicionarValor(FILE*arq3,FILE*ADD2, char line3[][MAX2], char noment3[MAX]);
void limparBuffer(void);

void pularLinha(FILE *arquivo);

int main(){
       char nomeuser[MAX], nomentrada[MAX], senha[MAX], senhaentrada[MAX],  linha[MAX][MAX2];
       int g,inicio,ch, ph ,i,w = 0, escolha, encontrado = 0,contadornom = 0, contadorvalor = 0;
       FILE*registro_arq1;
       FILE*retirada_arq;
       FILE*adicionar_arq;
       
     printf("*************************************************\n\n");


     printf("_______ SIMULADOR DE CONTROLE DE GASTOS _______\n\n");


     printf("*************************************************\n");

       printf("1.REGISTRAR \n 2.ENTRAR \n");
       scanf("%d", &inicio);
       
       if(inicio == 1 && contagem == 0){
         registro_arq1 = fopen("loginome.txt", "w");

        if(registro_arq1 == NULL){
        printf("Erro ao tentar abrir o arquivo!");
        return 1;
        }

          printf("<>Insira seu nome de usuario: ");
          scanf("%s", &usuario.nomeuser);
          fprintf(registro_arq1, "%s\n",usuario.nomeuser);
          fclose(registro_arq1);

          registro_arq1 = fopen("logiNsenha.txt", "w");

          if(registro_arq1 == NULL){
          printf("Erro ao tentar abrir o arquivo!");
          return 1;
          }


          printf("<>Insira uma senha: ");
          scanf("%s", senha);

           fprintf(registro_arq1, "%s\n", senha);
           fclose(registro_arq1);
        
          printf("\n\n|Registro salvo!|\n\n\n");

          contagem++;
       }

       else if (inicio == 1 && contagem == 1){
         printf("Voce ja possui um registro. Tente entrar com seu nome e senha.\n");
       }

       else{
        
        printf("<>Insira seu nome:\n ");
        scanf("%s", nomentrada);
        nomentrada[strcspn(nomentrada, "\n")] = '\0';

        registro_arq1 = fopen("loginome.txt", "r");

        if(registro_arq1 == NULL){
        printf("Erro ao tentar abrir o arquivo!");
        return 1;
        }

          while (fgets(linha[w], MAX2, registro_arq1) != NULL) {
            linha[w][strcspn(linha[w], "\n")] = '\0';
            
            if(strcmp(linha[w], nomentrada) == 0) {
             encontrado = 1;
             break;
            }
            w++;
      }
      if(encontrado != 1){
        while (fgets(linha[w], sizeof(linha[w]), registro_arq1) != NULL) {
            linha[w][strcspn(linha[w], "\n")] = '\0';
             printf("Nome invalido. Tente novamente\n");
             do{ 
               for(i = 1;i < 6; i++){
                   printf("<>Insira seu nome: \n");
                   scanf("%s", nomentrada);
                   nomentrada[strcspn(nomentrada, "\n")] = '\0';

                   if(strcmp(linha[w], nomentrada) == 0)
                     break;
                   else {
                     printf("Nome incorreta. Tente novamente. \n 1. Aperte enter e tente novamente\n\n");
                     while((ch = getchar()) != '\n' && ch != EOF);
                     getchar();
                   }
                   system("clear||cls");
                  }
                 if(i == 6){
                     printf("voce excedeu o limite de tentativas. \nTente novamente em 5 minutos.\n");
                     dormir(300);
                     i =i - 5;
                   }
                }while(strcmp(linha[w], nomentrada) != 0);
                break;
        }
      }
        encontrado = 0;
        fclose(registro_arq1);

        
        
        printf("<>Insira sua senha: \n");
        scanf("%s", senhaentrada);
        senhaentrada[strcspn(senhaentrada, "\n")] = '\0';

        registro_arq1 = fopen("logiNsenha.txt", "r");

        if(registro_arq1 == NULL){
        printf("Erro ao tentar abrir o arquivo!");
        return 1;
        }

        while (fgets(linha[w], sizeof(linha[w]), registro_arq1) != NULL) {
            linha[w][strcspn(linha[w], "\n")] = '\0';

            if(strcmp(linha[w], senhaentrada) == 0) {
             encontrado = 1;
             break;
            }
            w++;
      }
      if(encontrado != 1){
        while (fgets(linha[w], sizeof(linha[w]), registro_arq1) != NULL) {
            linha[w][strcspn(linha[w], "\n")] = '\0';
             printf("Senha invalida. Tente novamente\n");
             do{ 
               for(i = 1;i < 6; i++){
                   printf("<>Insira sua senha: \n");
                   scanf("%s", senhaentrada);
                   senhaentrada[strcspn(senhaentrada, "\n")] = '\0';

                   if(strcmp(linha[w], senhaentrada) == 0)
                     break;
                   else {
                     printf("Senha incorreta. Tente novamente. \n 1. Aperte enter e tente novamente\n\n");
                     while((ch = getchar()) != '\n' && ch != EOF);
                     getchar();
                   }
                   system("clear||cls");
                  }
                 if(i == 6){
                     printf("voce excedeu o limite de tentativas. \nTente novamente em 5 minutos.\n");
                     dormir(300);
                     i =i - 5;
                   }
                }while(strcmp(linha[w], senhaentrada) != 0);
                break;
        }
      }
        fclose(registro_arq1);

    }
         
      
        if(inicio == 1){
          registro_arq1= fopen("loginome.txt", "a");

          if(registro_arq1 == NULL){
            printf("Erro ao tentar abrir o arquivo!");
            return 1;
          }


         printf("-Entre com valor total de sua renda mensal em reais: ");
         scanf("%f", &usuario.valorEnt);
         fprintf(registro_arq1, "  %.2f\n", usuario.valorEnt);
         fclose(registro_arq1);
        }
          system("clear||cls");

        printf("[M*E*N*U]\n\n");
        printf("[1].Verificar valor de renda\n[2].Retirar dinheiro\n[3].Meus gastos\n[4].Adicionar valor\n[5].Excluir conta\n[6].Sair\n<> ");
        scanf("%d", &escolha);

        switch (escolha)
        {
          case 1:
           registro_arq1 = fopen("loginome.txt", "r");
           quantoPossuo(registro_arq1, linha[MAX][MAX2], nomentrada);
           fclose(registro_arq1);
             break;
          case 2:
           retirada(registro_arq1, linha[MAX][MAX2], nomentrada);
            break;
          case 3:
           gastos(retirada_arq, adicionar_arq);
            break;
          case 4:
            adicionarValor(registro_arq1, adicionar_arq, linha[MAX][MAX2], nomentrada);
              break;
          case 5:
          remove("loginome.txt");
          remove("logiNsenha.txt");
            break;  
          case 6:
            printf("Saindo...\n");
            break;
          default:
           printf("escolha uma opcao valida.");
             break;
         }
         w= 0;
    return 0;
}


char* executar_com_timestamp(char* buffer, size_t tamanhobuffer) {
   time_t agora; 
   struct tm *info_tempo; 
   time(&agora); 
   info_tempo = localtime(&agora); 
   // Escreve no buffer a data/hora formatada 
   snprintf(buffer, tamanhobuffer, "%02d/%02d/%04d %02d:%02d:%02d",
    info_tempo->tm_mday, 
    info_tempo->tm_mon + 1,
    info_tempo->tm_year + 1900, 
    info_tempo->tm_hour,
    info_tempo->tm_min,
    info_tempo->tm_sec); 
  return buffer; 
}

 void quantoPossuo(FILE*arq, char line[][], char noment[]){
     int encontrado2 = 0, x;
      char array[30];

        printf("_____________________________\n");
          arq = fopen("loginome.txt", "r");

          if(arq == NULL){
            printf("Erro ao tentar abrir o arquivo!");
            exit(1);
          }
          do{
          
          while (fgets(line[x], MAX2, arq) != NULL) {
            line[x][strcspn(line[x], "\n")] = '\0';

            if(strcmp(line[x], noment) == 0) {
              encontrado2 = 1;

               if(fgets(line[x], MAX2, arq) != NULL){
                usuario.valorEnt = atof(line[x]);//converte a string para float
                fscanf(arq, "%.2f", &usuario.valorEnt);
               printf("|                           |\n|                           |\n|         |%.2f|\n|                           |\n|                           |\n", usuario.valorEnt);
               printf("_____________________________\n");
               break;
        }
            }
            x++;
          }
        if(!encontrado2){
          printf("Nome nao encontrado. Tente novamente\n");
            }
        }while(encontrado2 != 1);
       fclose(arq);


    if(historico[quantidade-1].valorSai > 0.0){
         printf("___ULTIMO VALOR RETIRADO___\n");
         strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
         printf("___%.2f\n%s", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);
         
    }
    else printf("__Nenhum valor retirado\n");

    if(adicionar[quantidade2-1].valorAdicionado > 0.0){
         printf("___ULTIMO VALOR ADICIONADO___\n");
         strcpy(adicionar[quantidade2-1].funcao, executar_com_timestamp(array, sizeof(array)));
         printf("___%.2f\n%s", adicionar[quantidade2-1].valorAdicionado, adicionar[quantidade2-1].funcao);
    }
    else printf("__Nenhum valor adicionado\n");
}

float retirada(FILE*arq2, char line2[][MAX2], char noment2[]){
     int encontra_do2 = 0,encontrado3 = 0, x = 0;
     float subtr;
    FILE*retirada_arq = fopen("logs_retirada.txt", "a");  
    if (retirada_arq == NULL)
    {
        printf("Erro ao tentar abrir o arquivo");
        return 1;
    }
    
    char array[30];
    
    arq2 = fopen("loginome.txt", "r");
     if(arq2 == NULL){
      printf("Erro ao tentar abrir o arquivo");
      exit(1);
     }

        printf("_______________________________\n"); 

        while (fgets(line2[x], MAX2, arq2) != NULL) {
            line2[x][strcspn(line2[x], "\n")] = '\0';

            if(strcmp(line2[x], noment2) == 0) {
              encontrado3 = 1;
              fgets(line2[x], MAX2, arq2);
              usuario.valorEnt = atof(line2[x]);//converte a string para float
                 do{
                     do{ 
                         if(usuario.valorEnt > 0.0){
                            printf("<>Informe o valor a ser retirado:\n<> ");
                            scanf("%f", &historico[quantidade-1].valorSai);

                           if(historico[quantidade-1].valorSai == 0.0) printf("Nenhum valor foi inserido\n");

                         } 

                         else{
                            printf("Voce nao possui valor para retirar. Tente adicionar valor para retirar depois.\n");
                            break;
                         }

                     if(historico[quantidade-1].valorSai > usuario.valorEnt) printf("Erro ao tentar retirar o valor maior que o possuido\n");
                    }while(historico[quantidade-1].valorSai > usuario.valorEnt);
                  }while(historico[quantidade-1].valorSai == 0.0);
                  break;
                }
                x++;
              }
              if(!encontrado3){
                printf("Nome nao encontrado. Tente novamente\n");
                  }

      fclose(arq2);

    printf("_______________________________\n\n");
    
      do{
           printf("<>Escolha a opcao que se enquadre no motivo da retirada:\n1.Compras\n2.Contas domesticas\n3.servicos\n4.Doacoes\n5.Emprestimos\n6.Outro?\n<> ");
           scanf("%d", &historico[quantidade-1].motivo);

           switch (historico[quantidade-1].motivo)
            {
             case 1:
                 printf("1.pessoal\n2.Domestica\n<> \n");
                 scanf("%d",&historico[quantidade-1].motivo2);
                 if(historico[quantidade-1].motivo2 == 1){
                    for (int z = 0; z < quantidade; z++){
                     strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                     fprintf(retirada_arq, "%.2f|compras pessoais|.%s\n", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);
                    }
                  }     
                  else if(historico[quantidade-1].motivo2 == 2){
                      for (int z = 0; z < quantidade; z++){
                        fprintf(retirada_arq, "%.2f|compras domesticas|%s\n", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);
                      }
                    }
                  else printf("opcao invalida\n");
                     break;
              case 2:
                   printf("1.Agua\n2.Luz\n3.Gaz\n4.Aluguel\n5.Outro?\n<> \n");
                   scanf("%d", &historico[quantidade-1].motivo3);

                   if(historico[quantidade-1].motivo3 == 1){
                     for (int z = 0; z < quantidade; z++){
                        strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                        fprintf(retirada_arq, "%.2f|conta de agua|%s\n", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);
                     }
                    }
                   else if(historico[quantidade-1].motivo3 == 2){
                        for (int z = 0; z < quantidade; z++){
                         strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                         fprintf(retirada_arq, "%.2f|conta de luz|%s\n", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);
                       }
                      }
                  else if(historico[quantidade-1].motivo3 == 3){
                       for (int z = 0; z < quantidade; z++){
                         strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                         fprintf(retirada_arq, "%.2f|conta de gaz|%s\n", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);
                       }
                      }
                    else if(historico[quantidade-1].motivo3 == 4){
                       for (int z = 0; z < quantidade; z++){
                          strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                          fprintf(retirada_arq, "%.2f|conta de alugel|%s\n", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);
                       }
                     }

                    else{
                        printf("Descreva qual: \n");
                        scanf("%[^\n]", historico[quantidade-1].descricao);

                        for (int z = 0; z < quantidade; z++){
                         strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                         fprintf(retirada_arq, "%.2f|%s|%s\n", historico[quantidade-1].valorSai, historico[quantidade-1].descricao, historico[quantidade-1].funcao);
                       }
                     }  
               break;
              case 3:
                    printf("1.Estudos\n2.Sistemas(software e etc.)\n3.Empregados\n4.Outro?\n<> \n");
                    scanf("%d", historico[quantidade-1].motivo4);
                    if(historico[quantidade-1].motivo4 == 1){
                      for (int z = 0; z < quantidade; z++){
                       strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                       fprintf(retirada_arq, "%.2f|servicos de estudo(cursos, aulas particulares, consultoria educacional e etc. )|%s", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);
                      }
                    }
                    else if(historico[quantidade-1].motivo4 == 2){
                     for (int z = 0; z < quantidade; z++){
                       strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                       fprintf(retirada_arq, "%.2f|servico de sistemas(softwares de segurança, alexa, ia e etc.)|%s", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);
                     }
                    }
                    else if(historico[quantidade-1].motivo4 == 3){
                      for (int z = 0; z < quantidade; z++){
                        strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                       fprintf(retirada_arq, "%.2f|servicos de empregados|%s ", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);
                     }
                    }
                    else{
                       printf("Descreva qual: \n");
                       scanf("%[^\n]", historico[quantidade-1].descricao2);
                       for (int z = 0; z < quantidade; z++){
                           strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                           fprintf(retirada_arq, "%.2f|%s|%s\n", historico[quantidade-1].valorSai, historico[quantidade-1].descricao2, historico[quantidade-1].funcao);
                         }
                     }
               break;
               case 4:
                    strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|doacao|%s\n", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);
               break;

               case 5:
                    strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|emprestimo|%s\n", historico[quantidade-1].valorSai, historico[quantidade-1].funcao);               
               break;

               case 6:
                     printf("Descreva qual(-A para parar): \n");
                     scanf("%[^\n]", historico[quantidade-1].descricao);

                     for (int z = 0; z < quantidade; z++){
                       strcpy(historico[quantidade-1].funcao, executar_com_timestamp(array, sizeof(array)));
                       fprintf(retirada_arq, "%.2f|%s|%s\n", historico[quantidade-1].valorSai, historico[quantidade-1].descricao3, historico[quantidade-1].funcao);
                     }
               break;
              default:
                     printf("digite uma opcao valida\n");
               break;
            }
       }while(historico[quantidade-1].motivo > 6 || historico[quantidade-1].motivo == 0);
    
     fclose(retirada_arq);
     system("clear||cls");

       arq2 = fopen("loginome.txt", "r");
       if(arq2 == NULL){
          printf("Erro ao tentar abrir o arquivo");
          exit(1);
         }
          
          while (fgets(line2[x], MAX2, arq2) != NULL) {
            line2[x][strcspn(line2[x], "\n")] = '\0';

            if(strcmp(line2[x], noment2) == 0) {
              encontra_do2 = 1;

               if(fgets(line2[x], MAX2, arq2) != NULL){
                usuario.valorEnt = atof(line2[x]);//converte a string para float
                subtr = usuario.valorEnt - historico[quantidade-1].valorSai;
                printf("-Valor atualizado.\n__________________\n_____|%.2f|______\n__________________\n",subtr);
                fclose(arq2);
                break;
               }
              }
              x++;
            }
         if(!encontra_do2){
          printf("Valor não atualizado. Nome não encontrado.\n");
            }

            arq2 = fopen("loginome.txt", "w");
            if(arq2 == NULL){
              printf("Erro ao tentar abrir o arquivo");
              exit(1);
             }
              

             while (fgets(line2[x], MAX2, arq2) != NULL) {
                line2[x][strcspn(line2[x], "\n")] = '\0';

                if(strcmp(line2[x], noment2) == 0) {
                  encontra_do2 = 1;
                  sprintf(line2[x], "%.2f", subtr);
                   break;
                  }
                  x++;
                }
            if (!encontra_do2){
              printf("Valor não atualizado. Nome não encontrado.\n");
                }
            fclose(arq2);
           
            arq2 = fopen("loginome.txt", "w");
            if(arq2 == NULL){
              printf("Erro ao tentar abrir o arquivo");
              exit(1);
             }
              for (int i = 0; i < MAX; i += 2) {
                 // escreve o nome
                   fprintf(arq2, "%s\n", line2[i]);

                  // escreve o valor (convertendo string para número se precisar)
                  double valor = atof(line2[i+1]); 
                   fprintf(arq2, "%.2f\n", valor);
                      }
              fclose(arq2);
    x = 0;
    quantidade++;
    getchar();

    return historico[quantidade-1].valorSai;
}

void gastos(FILE*RET, FILE*ADD){
    printf("__________________________\n |----------HISTORICO DE GASTOS----------|\n");
    printf("__________________________");
     char linha5[200];
     RET = fopen("logs_retirada.txt","r");

    if(RET == NULL){
        printf("ERRO ao tentar abrir o arquivo!");
        exit(1);
    }
    while(fgets(linha5, sizeof(linha5), RET) != NULL){
      printf("%s", linha5);
    }
  fclose(RET);

  ADD = fopen("logs_adicionar.txt","r");

    if(ADD == NULL){
        printf("ERRO ao tentar abrir o arquivo!");
        exit(1);
    }
    while(fgets(linha5, sizeof(linha5), ADD) != NULL){
      printf("%s", linha5);
    }
    fclose(ADD);

}

float adicionarValor(FILE*arq3, FILE*ADD2, char line3[][], char noment3[MAX]){ //nem aqui o valor ta sendo atulizado!!!
       int encontra_do3 = 0, x ;
       float subtr;
       char array[30];
     printf("_______________________________\n");

     do{
          printf("<>Informe o valor que deseja adicionar:\n<> ");
          scanf("%f", &adicionar[quantidade2-1].valorAdicionado); //veja qua a variavel quantidade não altera de fato , ela apenas dar um resultado temporario para o indice do vetor, ou seja, o valor de quantidade é sempre 1, mas o indice do vetor é alterado, por exemplo, historico[0], historico[1], historico[2] e etc.
                         
          if(adicionar[quantidade2-1].valorAdicionado == 0.0) printf("Nenhum valor foi inserido\n");
                           
      }while(adicionar[quantidade2-1].valorAdicionado == 0.0);

          ADD2 = fopen("logs_adicionar.txt", "a");
          if (ADD2 == NULL){
            printf("Erro ao tentar abrir o arquivo");
            exit(1);
          }
         
          strcpy(adicionar[quantidade2-1].funcao, executar_com_timestamp(array, sizeof(array)));
          fprintf(ADD2, "%.2f|adicao de valor|%s\n", adicionar[quantidade2-1].valorAdicionado, adicionar[quantidade2-1].funcao);
          fclose(ADD2);




        arq3 = fopen("loginome.txt", "w");
                   
        if(arq3 == NULL){
          printf("Erro ao tentar abrir o arquivo");
          exit(1);
       }
       fprintf(arq3, "%s\n%.2f", usuario.nomeuser, usuario.valorEnt);
       fclose(arq3);

       arq3 = fopen("loginome.txt", "r");
       if(arq3 == NULL){
          printf("Erro ao tentar abrir o arquivo");
          exit(1);
         }
          
          while (fgets(line3[x], MAX2, arq3) != NULL) {
            line3[x][strcspn(line3[x], "\n")] = '\0';

            if(strcmp(line3[x], noment3) == 0) {
              encontra_do3 = 1;

               if(fgets(line3[x], MAX2, arq3) != NULL){
                usuario.valorEnt = atof(line3[x]);//converte a string para float
                subtr = usuario.valorEnt + historico[quantidade-1].valorSai;
                printf("-Valor atualizado.\n__________________\n_____|%.2f|______\n__________________\n",subtr);
                fclose(arq3);
                break;
               }
              }
              x++;
            }
         if(!encontra_do3){
          printf("Valor não atualizado. Nome não encontrado.\n");
            }

            arq3 = fopen("loginome.txt", "w");
            if(arq3 == NULL){
              printf("Erro ao tentar abrir o arquivo");
              exit(1);
             }
              

             while (fgets(line3[x], MAX2, arq3) != NULL) {
                line3[x][strcspn(line3[x], "\n")] = '\0';

                if(strcmp(line3[x], noment3) == 0) {
                  encontra_do3 = 1;
                  sprintf(line3[x], "%.2f", subtr);
                   break;
                  }
                  x++;
                }
            if (!encontra_do3){
              printf("Valor não atualizado. Nome não encontrado.\n");
                }
            fclose(arq3);
           
            arq3 = fopen("loginome.txt", "w");
            if(arq3 == NULL){
              printf("Erro ao tentar abrir o arquivo");
              exit(1);
             }
              for (int i = 0; i < MAX; i += 2) {
                 // escreve o nome
                   fprintf(arq3, "%s\n", line3[i]);

                  // escreve o valor (convertendo string para número se precisar)
                  double valor = atof(line3[i+1]); 
                   fprintf(arq3, "%.2f\n", valor);
                      }
              fclose(arq3);

              x = 0;
              quantidade2++;
      
}

void limparBuffer(void) {
    int c;
    // Lê e descarta todos os caracteres até nova linha ou EOF
    while ((c = getchar()) != '\n' && c != EOF) {
        // apenas descarta
    }
}

//escolhemos o tipo de arquivo de texto para gravar os dados, pois é um tipo de arquivo mais simples de ser manipulado, ou seja, para ler e escrever os dados, alem disso, o arquivo de texto é mais leve do que um arquivo binário, ou seja, ele ocupa menos espaço no disco, alem disso, o arquivo de texto é mais fácil de ser editado manualmente, ou seja, ele pode ser aberto e editado com um editor de texto comum, como o bloco de notas, por exemplo.
//além de sua portabilidade, ou seja, um arquivo de texto pode ser lido e escrito em qualquer sistema operacional, sem a necessidade de conversão de formato, alem disso, o arquivo de texto é mais fácil de ser compartilhado, ou seja, ele pode ser enviado por email ou compartilhado em nuvem sem a necessidade de software específico para abrir o arquivo.
//esse sistema de controle de gastos é um projeto simples, mas que pode ser expandido e melhorado de diversas formas, como por exemplo, adicionando a funcionalidade de editar ou excluir gastos, ou seja, para corrigir erros ou atualizar informações, alem disso, pode ser adicionado a funcionalidade de gerar relatórios ou gráficos para visualizar melhor os gastos, ou seja, para identificar padrões ou tendências nos gastos.