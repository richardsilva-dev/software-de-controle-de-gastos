# 💸 Software de Controle de Gastos (C)

Aplicação de terminal feita em **linguagem C** para ajudar no controle simples de gastos pessoais.

## 📌 Objetivo

Permitir que o usuário:
- registre uma conta local com nome e senha;
- informe sua renda mensal;
- registre retiradas com categorias;
- adicione valores extras;
- consulte o saldo disponível e o histórico de movimentações.

## ⚙️ Funcionalidades atuais

- Cadastro e login local via arquivos `.txt`.
- Registro da renda mensal inicial.
- Retirada de valores com motivo/categoria.
- Adição de valores ao saldo.
- Registro de logs com data e hora.
- Opção de exclusão da conta local.

## 📁 Arquivos gerados pela aplicação

Durante o uso, o programa pode criar/atualizar os seguintes arquivos:

- `loginome.txt` → nome de usuário e renda.
- `logiNsenha.txt` → senha da conta.
- `logs_retirada.txt` → histórico de retiradas.
- `logs_adicionar.txt` → histórico de adições (quando aplicável).

> Esses arquivos são locais e não possuem criptografia.

## 🧰 Requisitos

- Compilador C (GCC ou Clang).
- Terminal Linux, macOS ou Windows.

## 🚀 Como compilar e executar

### Linux / macOS

```bash
gcc -o main main.c
./main
```

### Windows (MinGW)

```bash
gcc -o main.exe main.c
main.exe
```

## 🖥️ Fluxo básico de uso

1. Escolha `1` para registrar ou `2` para entrar.
2. Após login/cadastro, selecione uma opção no menu.
3. Registre retiradas/adicionais conforme necessário.
4. Consulte o saldo e histórico regularmente.

## ⚠️ Limitações conhecidas

- Persistência baseada em arquivos texto simples.
- Suporte a apenas um cadastro por execução/ambiente de arquivos atual.
- Não há criptografia de senha.
- Estruturas e validações ainda podem ser melhoradas para produção.

## 🛣️ Melhorias sugeridas

- Hash de senha (em vez de texto puro).
- Banco de dados (SQLite) para maior confiabilidade.
- Relatórios mensais por categoria.
- Exportação para CSV/JSON.
- Interface gráfica ou web no futuro.

## 📄 Licença

Este projeto está sob a licença definida no arquivo [LICENSE](./LICENSE).
