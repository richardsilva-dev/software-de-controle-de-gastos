#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#ifdef _WIN32
  #include <windows.h>
  #define dormir(ms) Sleep(ms)
  #define LIMPAR_TELA() system("cls")
#else
  #include <unistd.h>
  #define dormir(ms) usleep((ms) * 1000)
  #define LIMPAR_TELA() system("clear")
#endif

#define MAX 50
#define MAX2 256
#define MAX_TIMESTAMP 32
#define LOGIN_FILE "loginome.txt"
#define PASS_FILE "logiNsenha.txt"
#define LOG_RET_FILE "logs_retirada.txt"
#define LOG_ADD_FILE "logs_adicionar.txt"

struct retirada {
    float valorSai;
    int motivo, motivo2, motivo3, motivo4;
    char descricao[100], descricao2[100], descricao3[100];
    char funcao[MAX_TIMESTAMP];
};

struct user {
    float valorEnt;
    char nomeuser[MAX];
};

struct add {
    float valorAdicionado;
    char funcao[MAX_TIMESTAMP];
};

static struct user usuario;
static struct add adicionar[MAX];
static struct retirada historico[MAX];
static int quantidade = 0;
static int quantidade2 = 0;
static int contagem = 0;

static void limparBuffer(void);
static void lerLinha(char *buf, size_t tam);
static void removerQuebraLinha(char *s);
static int confirmarArquivoExiste(const char *nome);
static int carregarSaldo(const char *nome, float *saldo);
static int salvarSaldo(const char *nome, float saldo);
static void registrarUsuario(void);
static int autenticarUsuario(char *nomentrada, size_t tamNome);

char *executar_com_timestamp(char *buffer, size_t tamanhobuffer);
void quantoPossuo(FILE *arq, char line[][MAX2], char noment[MAX]);
float retirada(FILE *arq2, char line2[][MAX2], char noment2[MAX]);
void gastos(FILE *RET, FILE *ADD);
float adicionarValor(FILE *arq3, FILE *ADD2, char line3[][MAX2], char noment3[MAX]);

int main(void) {
    char nomeuser[MAX], nomentrada[MAX], senha[MAX], senhaentrada[MAX], linha[MAX][MAX2];
    int inicio, escolha;
    FILE *registro_arq1 = NULL;
    FILE *retirada_arq = NULL;
    FILE *adicionar_arq = NULL;

    printf("*************************************************\n\n");
    printf("_______ SIMULADOR DE CONTROLE DE GASTOS _______\n\n");
    printf("*************************************************\n");
    printf("1.REGISTRAR \n2.ENTRAR \n<> ");

    if (scanf("%d", &inicio) != 1) {
        printf("Entrada invalida.\n");
        return 1;
    }
    limparBuffer();

    if (inicio == 1) {
        if (confirmarArquivoExiste(LOGIN_FILE) || confirmarArquivoExiste(PASS_FILE)) {
            printf("Voce ja possui um registro. Tente entrar com seu nome e senha.\n");
            return 0;
        }

        registrarUsuario();
        contagem = 1;

        printf("\n\n|Registro salvo!|\n\n\n");
    } else {
        if (!confirmarArquivoExiste(LOGIN_FILE) || !confirmarArquivoExiste(PASS_FILE)) {
            printf("Nenhum registro encontrado. Faça o registro primeiro.\n");
            return 0;
        }

        printf("<>Insira seu nome: \n");
        lerLinha(nomentrada, sizeof(nomentrada));

        printf("<>Insira sua senha: \n");
        lerLinha(senhaentrada, sizeof(senhaentrada));

        if (!autenticarUsuario(nomentrada, sizeof(nomentrada))) {
            printf("Nome invalido.\n");
            return 0;
        }

        FILE *fpSenha = fopen(PASS_FILE, "r");
        if (!fpSenha) {
            printf("Erro ao tentar abrir o arquivo!\n");
            return 1;
        }

        char senhaArquivo[MAX2];
        if (!fgets(senhaArquivo, sizeof(senhaArquivo), fpSenha)) {
            fclose(fpSenha);
            printf("Erro ao ler senha.\n");
            return 1;
        }
        fclose(fpSenha);
        removerQuebraLinha(senhaArquivo);

        if (strcmp(senhaArquivo, senhaentrada) != 0) {
            printf("Senha invalida.\n");
            return 0;
        }
    }

    if (inicio == 1) {
        printf("-Entre com valor total de sua renda mensal em reais:\n<>");
        if (scanf("%f", &usuario.valorEnt) != 1) {
            printf("Valor invalido.\n");
            return 1;
        }
        limparBuffer();

        if (!salvarSaldo(usuario.nomeuser, usuario.valorEnt)) {
            printf("Erro ao salvar a renda.\n");
            return 1;
        }
    } else {
        if (!carregarSaldo(nomentrada, &usuario.valorEnt)) {
            printf("Nao foi possivel localizar seu saldo.\n");
            return 1;
        }
        strcpy(usuario.nomeuser, nomentrada);
    }

    LIMPAR_TELA();

    printf("[M*E*N*U]\n\n");
    printf("[1].Verificar valor de renda\n[2].Retirar dinheiro\n[3].Meus gastos\n[4].Adicionar valor\n[5].Excluir conta\n[6].Sair\n<> ");
    if (scanf("%d", &escolha) != 1) {
        printf("Escolha invalida.\n");
        return 1;
    }
    limparBuffer();

    switch (escolha) {
        case 1:
            registro_arq1 = fopen(LOGIN_FILE, "r");
            if (!registro_arq1) {
                printf("Erro ao tentar abrir o arquivo!\n");
                return 1;
            }
            quantoPossuo(registro_arq1, linha, nomentrada);
            fclose(registro_arq1);
            break;

        case 2:
            retirada_arq = NULL;
            retirada(registro_arq1, linha, nomentrada);
            break;

        case 3:
            gastos(retirada_arq, adicionar_arq);
            break;

        case 4:
            adicionarValor(registro_arq1, adicionar_arq, linha, nomentrada);
            break;

        case 5:
            remove(LOGIN_FILE);
            remove(PASS_FILE);
            remove(LOG_RET_FILE);
            remove(LOG_ADD_FILE);
            printf("Conta excluida.\n");
            break;

        case 6:
            printf("Saindo...\n");
            break;

        default:
            printf("escolha uma opcao valida.\n");
            break;
    }

    return 0;
}

static void removerQuebraLinha(char *s) {
    s[strcspn(s, "\n")] = '\0';
}

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void lerLinha(char *buf, size_t tam) {
    if (fgets(buf, (int)tam, stdin) != NULL) {
        removerQuebraLinha(buf);
    } else {
        buf[0] = '\0';
    }
}

static int confirmarArquivoExiste(const char *nome) {
    FILE *fp = fopen(nome, "r");
    if (!fp) return 0;
    fclose(fp);
    return 1;
}

char *executar_com_timestamp(char *buffer, size_t tamanhobuffer) {
    time_t agora;
    struct tm *info_tempo;
    time(&agora);
    info_tempo = localtime(&agora);
    if (!info_tempo) {
        snprintf(buffer, tamanhobuffer, "00/00/0000 00:00:00");
        return buffer;
    }
    snprintf(buffer, tamanhobuffer, "%02d/%02d/%04d %02d:%02d:%02d",
             info_tempo->tm_mday,
             info_tempo->tm_mon + 1,
             info_tempo->tm_year + 1900,
             info_tempo->tm_hour,
             info_tempo->tm_min,
             info_tempo->tm_sec);
    return buffer;
}

static int carregarSaldo(const char *nome, float *saldo) {
    FILE *arq = fopen(LOGIN_FILE, "r");
    if (!arq) return 0;

    char nomeArquivo[MAX2];
    char valorStr[MAX2];
    int encontrado = 0;

    while (fgets(nomeArquivo, sizeof(nomeArquivo), arq) != NULL) {
        removerQuebraLinha(nomeArquivo);

        if (fgets(valorStr, sizeof(valorStr), arq) == NULL)
            break;
        removerQuebraLinha(valorStr);

        if (strcmp(nomeArquivo, nome) == 0) {
            *saldo = (float)atof(valorStr);
            encontrado = 1;
            break;
        }
    }

    fclose(arq);
    return encontrado;
}

static int salvarSaldo(const char *nome, float saldo) {
    FILE *arq = fopen(LOGIN_FILE, "w");
    if (!arq) return 0;
    fprintf(arq, "%s\n%.2f\n", nome, saldo);
    fclose(arq);
    return 1;
}

static void registrarUsuario(void) {
    FILE *registro_arq1 = fopen(LOGIN_FILE, "w");
    FILE *senha_arq = fopen(PASS_FILE, "w");

    if (!registro_arq1 || !senha_arq) {
        if (registro_arq1) fclose(registro_arq1);
        if (senha_arq) fclose(senha_arq);
        printf("Erro ao tentar abrir o arquivo!\n");
        exit(1);
    }

    printf("<>Insira seu nome de usuario: ");
    lerLinha(usuario.nomeuser, sizeof(usuario.nomeuser));

    printf("<>Insira uma senha: ");
    char senha[MAX];
    lerLinha(senha, sizeof(senha));

    fprintf(registro_arq1, "%s\n", usuario.nomeuser);
    fprintf(senha_arq, "%s\n", senha);

    fclose(registro_arq1);
    fclose(senha_arq);
}

static int autenticarUsuario(char *nomentrada, size_t tamNome) {
    (void)tamNome;
    return carregarSaldo(nomentrada, &usuario.valorEnt) || confirmarArquivoExiste(LOGIN_FILE);
}

void quantoPossuo(FILE *arq, char line[][MAX2], char noment[MAX2]) {
    (void)line;
    int encontrado2 = 0;
    char array[MAX_TIMESTAMP];

    printf("_____________________________\n");

    char nomeArquivo[MAX2];
    char valorStr[MAX2];

    while (fgets(nomeArquivo, sizeof(nomeArquivo), arq) != NULL) {
        removerQuebraLinha(nomeArquivo);
        if (fgets(valorStr, sizeof(valorStr), arq) == NULL)
            break;
        removerQuebraLinha(valorStr);

        if (strcmp(nomeArquivo, noment) == 0) {
            usuario.valorEnt = (float)atof(valorStr);
            encontrado2 = 1;
            printf("|         |%.2f||         |\n", usuario.valorEnt);
            break;
        }
    }

    if (!encontrado2) {
        printf("Nome nao encontrado.\n");
    }

    fclose(arq);
    printf("_____________________________\n");

    if (historico[quantidade > 0 ? quantidade - 1 : 0].valorSai > 0.0f) {
        printf("___ULTIMO VALOR RETIRADO___\n");
        strcpy(historico[quantidade > 0 ? quantidade - 1 : 0].funcao,
               executar_com_timestamp(array, sizeof(array)));
        printf("___%.2f\n%s\n", historico[quantidade > 0 ? quantidade - 1 : 0].valorSai,
               historico[quantidade > 0 ? quantidade - 1 : 0].funcao);
    } else {
        printf("__Nenhum valor retirado\n");
    }

    if (adicionar[quantidade2 > 0 ? quantidade2 - 1 : 0].valorAdicionado > 0.0f) {
        printf("___ULTIMO VALOR ADICIONADO___\n");
        strcpy(adicionar[quantidade2 > 0 ? quantidade2 - 1 : 0].funcao,
               executar_com_timestamp(array, sizeof(array)));
        printf("___%.2f\n%s\n", adicionar[quantidade2 > 0 ? quantidade2 - 1 : 0].valorAdicionado,
               adicionar[quantidade2 > 0 ? quantidade2 - 1 : 0].funcao);
    } else {
        printf("__Nenhum valor adicionado\n");
    }
}

float retirada(FILE *arq2, char line2[][MAX2], char noment2[MAX2]) {
    (void)arq2;
    (void)line2;
    int encontrado = 0;
    float saldoAtual = 0.0f;
    char array[MAX_TIMESTAMP];

    if (!carregarSaldo(noment2, &saldoAtual)) {
        printf("Nome nao encontrado. Tente novamente\n");
        return 0.0f;
    }

    printf("_______________________________\n");

    do {
        printf("<>Informe o valor a ser retirado:\n<> ");
        if (scanf("%f", &historico[quantidade].valorSai) != 1) {
            printf("Valor invalido.\n");
            limparBuffer();
            continue;
        }
        limparBuffer();

        if (historico[quantidade].valorSai <= 0.0f) {
            printf("Nenhum valor foi inserido\n");
        } else if (historico[quantidade].valorSai > saldoAtual) {
            printf("Erro ao tentar retirar o valor maior que o possuido\n");
            historico[quantidade].valorSai = 0.0f;
        }
    } while (historico[quantidade].valorSai <= 0.0f);

    FILE *retirada_arq = fopen(LOG_RET_FILE, "a");
    if (retirada_arq == NULL) {
        printf("Erro ao tentar abrir o arquivo\n");
        return 0.0f;
    }

    do {
        printf("<>Escolha a opcao que se enquadre no motivo da retirada:\n1.Compras\n2.Contas domesticas\n3.servicos\n4.Doacoes\n5.Emprestimos\n6.Outro?\n<> ");
        if (scanf("%d", &historico[quantidade].motivo) != 1) {
            printf("digite uma opcao valida\n");
            limparBuffer();
            continue;
        }
        limparBuffer();

        switch (historico[quantidade].motivo) {
            case 1:
                printf("1.pessoal\n2.Domestica\n<> \n");
                scanf("%d", &historico[quantidade].motivo2);
                limparBuffer();
                if (historico[quantidade].motivo2 == 1) {
                    strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|compras pessoais|%s\n", historico[quantidade].valorSai, historico[quantidade].funcao);
                } else if (historico[quantidade].motivo2 == 2) {
                    strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|compras domesticas|%s\n", historico[quantidade].valorSai, historico[quantidade].funcao);
                } else {
                    printf("opcao invalida\n");
                    continue;
                }
                break;

            case 2:
                printf("1.Agua\n2.Luz\n3.Gaz\n4.Aluguel\n5.Outro?\n<> \n");
                scanf("%d", &historico[quantidade].motivo3);
                limparBuffer();
                if (historico[quantidade].motivo3 == 1) {
                    strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|conta de agua|%s\n", historico[quantidade].valorSai, historico[quantidade].funcao);
                } else if (historico[quantidade].motivo3 == 2) {
                    strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|conta de luz|%s\n", historico[quantidade].valorSai, historico[quantidade].funcao);
                } else if (historico[quantidade].motivo3 == 3) {
                    strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|conta de gaz|%s\n", historico[quantidade].valorSai, historico[quantidade].funcao);
                } else if (historico[quantidade].motivo3 == 4) {
                    strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|conta de alugel|%s\n", historico[quantidade].valorSai, historico[quantidade].funcao);
                } else {
                    printf("Descreva qual: \n");
                    lerLinha(historico[quantidade].descricao, sizeof(historico[quantidade].descricao));
                    strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|%s|%s\n", historico[quantidade].valorSai, historico[quantidade].descricao, historico[quantidade].funcao);
                }
                break;

            case 3:
                printf("1.Estudos\n2.Sistemas(software e etc.)\n3.Empregados\n4.Outro?\n<> \n");
                scanf("%d", &historico[quantidade].motivo4);
                limparBuffer();
                if (historico[quantidade].motivo4 == 1) {
                    strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|servicos de estudo(cursos, aulas particulares, consultoria educacional e etc. )|%s\n", historico[quantidade].valorSai, historico[quantidade].funcao);
                } else if (historico[quantidade].motivo4 == 2) {
                    strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|servico de sistemas(softwares de segurança, alexa, ia e etc.)|%s\n", historico[quantidade].valorSai, historico[quantidade].funcao);
                } else if (historico[quantidade].motivo4 == 3) {
                    strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|servicos de empregados|%s\n", historico[quantidade].valorSai, historico[quantidade].funcao);
                } else {
                    printf("Descreva qual: \n");
                    lerLinha(historico[quantidade].descricao2, sizeof(historico[quantidade].descricao2));
                    strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                    fprintf(retirada_arq, "%.2f|%s|%s\n", historico[quantidade].valorSai, historico[quantidade].descricao2, historico[quantidade].funcao);
                }
                break;

            case 4:
                strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                fprintf(retirada_arq, "%.2f|doacao|%s\n", historico[quantidade].valorSai, historico[quantidade].funcao);
                break;

            case 5:
                strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                fprintf(retirada_arq, "%.2f|emprestimo|%s\n", historico[quantidade].valorSai, historico[quantidade].funcao);
                break;

            case 6:
                printf("Descreva qual(-A para parar): \n");
                lerLinha(historico[quantidade].descricao3, sizeof(historico[quantidade].descricao3));
                strcpy(historico[quantidade].funcao, executar_com_timestamp(array, sizeof(array)));
                fprintf(retirada_arq, "%.2f|%s|%s\n", historico[quantidade].valorSai, historico[quantidade].descricao3, historico[quantidade].funcao);
                break;

            default:
                printf("digite uma opcao valida\n");
                continue;
        }
        encontrado = 1;
    } while (!encontrado);

    fclose(retirada_arq);

    saldoAtual -= historico[quantidade].valorSai;
    if (!salvarSaldo(noment2, saldoAtual)) {
        printf("Falha ao atualizar saldo.\n");
        return historico[quantidade].valorSai;
    }

    printf("-Valor atualizado.\n__________________\n_____|%.2f|______\n__________________\n", saldoAtual);

    quantidade++;
    return historico[quantidade - 1].valorSai;
}

void gastos(FILE *RET, FILE *ADD) {
    (void)RET;
    (void)ADD;
    printf("__________________________\n |----------HISTORICO DE GASTOS----------|\n");
    printf("__________________________\n");

    char linha5[200];
    FILE *fp = fopen(LOG_RET_FILE, "r");
    if (!fp) {
        printf("Sem retiradas registradas.\n");
    } else {
        while (fgets(linha5, sizeof(linha5), fp) != NULL) {
            printf("%s", linha5);
        }
        fclose(fp);
    }

    fp = fopen(LOG_ADD_FILE, "r");
    if (!fp) {
        printf("Sem adicoes registradas.\n");
    } else {
        while (fgets(linha5, sizeof(linha5), fp) != NULL) {
            printf("%s", linha5);
        }
        fclose(fp);
    }
}

float adicionarValor(FILE *arq3, FILE *ADD2, char line3[][MAX2], char noment3[MAX]) {
    (void)arq3;
    (void)ADD2;
    (void)line3;
    int encontra_do3 = 0;
    float saldoAtual = 0.0f;
    char array[MAX_TIMESTAMP];

    if (!carregarSaldo(noment3, &saldoAtual)) {
        printf("Nome nao encontrado.\n");
        return 0.0f;
    }

    printf("_______________________________\n");

    do {
        printf("<>Informe o valor que deseja adicionar:\n<> ");
        if (scanf("%f", &adicionar[quantidade2].valorAdicionado) != 1) {
            printf("Valor invalido.\n");
            limparBuffer();
            continue;
        }
        limparBuffer();

        if (adicionar[quantidade2].valorAdicionado == 0.0f) {
            printf("Nenhum valor foi inserido\n");
        }
    } while (adicionar[quantidade2].valorAdicionado == 0.0f);

    FILE *fpAdd = fopen(LOG_ADD_FILE, "a");
    if (!fpAdd) {
        printf("Erro ao tentar abrir o arquivo\n");
        return 0.0f;
    }

    strcpy(adicionar[quantidade2].funcao, executar_com_timestamp(array, sizeof(array)));
    fprintf(fpAdd, "%.2f|adicao de valor|%s\n", adicionar[quantidade2].valorAdicionado, adicionar[quantidade2].funcao);
    fclose(fpAdd);

    saldoAtual += adicionar[quantidade2].valorAdicionado;
    if (!salvarSaldo(noment3, saldoAtual)) {
        printf("Falha ao atualizar saldo.\n");
        return adicionar[quantidade2].valorAdicionado;
    }

    printf("-Valor atualizado.\n__________________\n_____|%.2f|______\n__________________\n", saldoAtual);

    quantidade2++;
    encontra_do3 = 1;
    (void)encontra_do3;
    return adicionar[quantidade2 - 1].valorAdicionado;
}

//escolhemos o tipo de arquivo de texto para gravar os dados, pois é um tipo de arquivo mais simples de ser manipulado, ou seja, para ler e escrever os dados, alem disso, o arquivo de texto é mais leve do que um arquivo binário, ou seja, ele ocupa menos espaço no disco, alem disso, o arquivo de texto é mais fácil de ser editado manualmente, ou seja, ele pode ser aberto e editado com um editor de texto comum, como o bloco de notas, por exemplo.
//além de sua portabilidade, ou seja, um arquivo de texto pode ser lido e escrito em qualquer sistema operacional, sem a necessidade de conversão de formato, alem disso, o arquivo de texto é mais fácil de ser compartilhado, ou seja, ele pode ser enviado por email ou compartilhado em nuvem sem a necessidade de software específico para abrir o arquivo.
//esse sistema de controle de gastos é um projeto simples, mas que pode ser expandido e melhorado de diversas formas, como por exemplo, adicionando a funcionalidade de editar ou excluir gastos, ou seja, para corrigir erros ou atualizar informações, alem disso, pode ser adicionado a funcionalidade de gerar relatórios ou gráficos para visualizar melhor os gastos, ou seja, para identificar padrões ou tendências nos gastos.
