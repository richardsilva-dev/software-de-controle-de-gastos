#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME 50
#define MAX_PASS 50
#define MAX_LINE 256

static const char *ARQ_USUARIO = "loginome.txt";
static const char *ARQ_SENHA = "logiNsenha.txt";
static const char *ARQ_LOG_RET = "logs_retirada.txt";
static const char *ARQ_LOG_ADD = "logs_adicionar.txt";

static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static void timestamp_atual(char *buffer, size_t tamanho) {
    time_t agora = time(NULL);
    struct tm *info = localtime(&agora);
    if (info == NULL) {
        snprintf(buffer, tamanho, "00/00/0000 00:00:00");
        return;
    }
    strftime(buffer, tamanho, "%d/%m/%Y %H:%M:%S", info);
}

static int carregar_usuario(char *nome, size_t tam_nome, float *saldo) {
    FILE *f = fopen(ARQ_USUARIO, "r");
    if (!f) return 0;

    if (!fgets(nome, (int)tam_nome, f)) {
        fclose(f);
        return 0;
    }
    nome[strcspn(nome, "\n")] = '\0';

    char linha[MAX_LINE];
    if (!fgets(linha, sizeof(linha), f)) {
        fclose(f);
        return 0;
    }
    *saldo = strtof(linha, NULL);
    fclose(f);
    return 1;
}

static int salvar_usuario(const char *nome, float saldo) {
    FILE *f = fopen(ARQ_USUARIO, "w");
    if (!f) return 0;
    fprintf(f, "%s\n%.2f\n", nome, saldo);
    fclose(f);
    return 1;
}

static int salvar_senha(const char *senha) {
    FILE *f = fopen(ARQ_SENHA, "w");
    if (!f) return 0;
    fprintf(f, "%s\n", senha);
    fclose(f);
    return 1;
}

static int validar_login(const char *nome, const char *senha) {
    char nome_salvo[MAX_NAME] = {0};
    float saldo_dummy = 0.0f;
    if (!carregar_usuario(nome_salvo, sizeof(nome_salvo), &saldo_dummy)) return 0;

    FILE *f = fopen(ARQ_SENHA, "r");
    if (!f) return 0;

    char senha_salva[MAX_PASS] = {0};
    if (!fgets(senha_salva, sizeof(senha_salva), f)) {
        fclose(f);
        return 0;
    }
    fclose(f);
    senha_salva[strcspn(senha_salva, "\n")] = '\0';

    return strcmp(nome, nome_salvo) == 0 && strcmp(senha, senha_salva) == 0;
}

static void registrar_evento(const char *arquivo, float valor, const char *descricao) {
    FILE *f = fopen(arquivo, "a");
    if (!f) {
        printf("Erro ao abrir arquivo de log.\n");
        return;
    }

    char data[32];
    timestamp_atual(data, sizeof(data));
    fprintf(f, "%.2f|%s|%s\n", valor, descricao, data);
    fclose(f);
}

static void mostrar_logs(void) {
    char linha[MAX_LINE];

    FILE *ret = fopen(ARQ_LOG_RET, "r");
    printf("\n--- HISTORICO DE RETIRADAS ---\n");
    if (!ret) {
        printf("(sem retiradas registradas)\n");
    } else {
        while (fgets(linha, sizeof(linha), ret)) printf("%s", linha);
        fclose(ret);
    }

    FILE *add = fopen(ARQ_LOG_ADD, "r");
    printf("\n--- HISTORICO DE ADICOES ---\n");
    if (!add) {
        printf("(sem adicoes registradas)\n");
    } else {
        while (fgets(linha, sizeof(linha), add)) printf("%s", linha);
        fclose(add);
    }
    printf("\n");
}

static int registrar_usuario_fluxo(void) {
    char nome[MAX_NAME], senha[MAX_PASS];
    float renda = 0.0f;

    printf("<> Insira seu nome de usuario: ");
    if (scanf("%49s", nome) != 1) return 0;

    printf("<> Insira uma senha: ");
    if (scanf("%49s", senha) != 1) return 0;

    printf("<> Entre com valor total de sua renda mensal em reais: ");
    if (scanf("%f", &renda) != 1 || renda < 0.0f) {
        printf("Valor invalido.\n");
        return 0;
    }

    if (!salvar_usuario(nome, renda) || !salvar_senha(senha)) {
        printf("Erro ao salvar registro.\n");
        return 0;
    }

    printf("\n|Registro salvo com sucesso!|\n");
    return 1;
}

int main(void) {
    int inicio = 0;

    printf("*************************************************\n\n");
    printf("_______ SIMULADOR DE CONTROLE DE GASTOS _______\n\n");
    printf("*************************************************\n");
    printf("1.REGISTRAR\n2.ENTRAR\n<> ");

    if (scanf("%d", &inicio) != 1) {
        printf("Entrada invalida.\n");
        return 1;
    }

    if (inicio == 1) {
        if (!registrar_usuario_fluxo()) return 1;
    } else if (inicio == 2) {
        char nome[MAX_NAME], senha[MAX_PASS];

        printf("<> Insira seu nome: ");
        if (scanf("%49s", nome) != 1) return 1;

        printf("<> Insira sua senha: ");
        if (scanf("%49s", senha) != 1) return 1;

        if (!validar_login(nome, senha)) {
            printf("Nome ou senha invalidos.\n");
            return 1;
        }
    } else {
        printf("Opcao invalida.\n");
        return 1;
    }

    int executando = 1;
    while (executando) {
        int escolha = 0;
        char nome[MAX_NAME] = {0};
        float saldo = 0.0f;

        if (!carregar_usuario(nome, sizeof(nome), &saldo)) {
            printf("Conta nao encontrada.\n");
            return 1;
        }

        printf("\n[M*E*N*U]\n");
        printf("[1].Verificar valor de renda\n");
        printf("[2].Retirar dinheiro\n");
        printf("[3].Meus gastos\n");
        printf("[4].Adicionar valor\n");
        printf("[5].Excluir conta\n");
        printf("[6].Sair\n<> ");

        if (scanf("%d", &escolha) != 1) {
            printf("Entrada invalida.\n");
            break;
        }

        switch (escolha) {
            case 1:
                printf("\nSaldo atual: R$ %.2f\n", saldo);
                break;
            case 2: {
                float valor = 0.0f;
                printf("<> Informe o valor a ser retirado: ");
                if (scanf("%f", &valor) != 1 || valor <= 0.0f) {
                    printf("Valor invalido.\n");
                    limpar_buffer();
                    break;
                }
                if (valor > saldo) {
                    printf("Saldo insuficiente.\n");
                    break;
                }
                saldo -= valor;
                if (!salvar_usuario(nome, saldo)) {
                    printf("Erro ao atualizar saldo.\n");
                    break;
                }
                registrar_evento(ARQ_LOG_RET, valor, "retirada");
                printf("Retirada realizada. Novo saldo: R$ %.2f\n", saldo);
                break;
            }
            case 3:
                mostrar_logs();
                break;
            case 4: {
                float valor = 0.0f;
                printf("<> Informe o valor a ser adicionado: ");
                if (scanf("%f", &valor) != 1 || valor <= 0.0f) {
                    printf("Valor invalido.\n");
                    limpar_buffer();
                    break;
                }
                saldo += valor;
                if (!salvar_usuario(nome, saldo)) {
                    printf("Erro ao atualizar saldo.\n");
                    break;
                }
                registrar_evento(ARQ_LOG_ADD, valor, "adicao de valor");
                printf("Valor adicionado. Novo saldo: R$ %.2f\n", saldo);
                break;
            }
            case 5:
                remove(ARQ_USUARIO);
                remove(ARQ_SENHA);
                printf("Conta excluida com sucesso.\n");
                executando = 0;
                break;
            case 6:
                printf("Saindo...\n");
                executando = 0;
                break;
            default:
                printf("Escolha uma opcao valida.\n");
                break;
        }
    }

    return 0;
}
