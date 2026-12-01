/*
 * CRUD - Cadastro de Clientes
 *
 * Operacoes:
 *   1 - Inserir cliente
 *   2 - Consultar todos os clientes
 *   3 - Pesquisar cliente por CPF
 *   4 - Alterar dados de um cliente
 *   5 - Excluir cliente
 *   0 - Sair
 *
 * Os dados ficam em um vetor de registros (struct) na memoria e sao
 * gravados no arquivo "clientes.dat" a cada alteracao, para que nao se
 * percam ao fechar o programa.
 *
 * Compilar: gcc cadastro_clientes.c -o cadastro_clientes
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CLIENTES   100
#define TAM_CPF        12   /* 11 digitos + '\0' */
#define TAM_NOME       61
#define TAM_TELEFONE   21
#define TAM_EMAIL      61
#define ARQUIVO_DADOS  "clientes.dat"

/* ---------- Registros ---------- */

typedef struct {
    char  cpf[TAM_CPF];
    char  nome[TAM_NOME];
    char  telefone[TAM_TELEFONE];
    char  email[TAM_EMAIL];
    float limiteCompras;
} Cliente;

typedef struct {
    Cliente clientes[MAX_CLIENTES];
    int     total;
} Cadastro;

/* ---------- Funcoes auxiliares de entrada ---------- */

/* Le uma linha do teclado, removendo o '\n'. Descarta o excesso se a
 * linha for maior que o buffer. */
void lerTexto(const char *mensagem, char *destino, int tamanho) {
    printf("%s", mensagem);
    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }
    size_t len = strlen(destino);
    if (len > 0 && destino[len - 1] == '\n') {
        destino[len - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}

int textoVazio(const char *s) {
    while (*s) {
        if (!isspace((unsigned char)*s)) return 0;
        s++;
    }
    return 1;
}

/* Aceita o CPF com ou sem pontuacao (ex.: 123.456.789-09) e devolve
 * somente os 11 digitos em 'saida'. Retorna 1 se valido, 0 caso contrario. */
int normalizarCPF(const char *entrada, char *saida) {
    int n = 0;
    for (int i = 0; entrada[i] != '\0'; i++) {
        if (isdigit((unsigned char)entrada[i])) {
            if (n >= 11) return 0;
            saida[n++] = entrada[i];
        } else if (entrada[i] != '.' && entrada[i] != '-' && entrada[i] != ' ') {
            return 0;
        }
    }
    saida[n] = '\0';
    return n == 11;
}

/* Le um CPF ate que o usuario digite um valor em formato valido. */
void lerCPF(char *cpf) {
    char buffer[50];
    while (1) {
        lerTexto("CPF (11 digitos): ", buffer, sizeof(buffer));
        if (normalizarCPF(buffer, cpf)) return;
        printf("ERRO: CPF invalido. Digite 11 numeros (pontos e traco sao opcionais).\n");
    }
}

int emailValido(const char *email) {
    const char *arroba = strchr(email, '@');
    if (arroba == NULL || arroba == email) return 0;         /* precisa de '@' e algo antes */
    if (strchr(arroba + 1, '@') != NULL) return 0;           /* apenas um '@' */
    const char *ponto = strchr(arroba + 1, '.');
    if (ponto == NULL || ponto == arroba + 1) return 0;      /* dominio com '.' */
    if (*(ponto + 1) == '\0') return 0;                      /* algo depois do '.' */
    for (const char *p = email; *p; p++)
        if (isspace((unsigned char)*p)) return 0;
    return 1;
}

int telefoneValido(const char *tel) {
    int digitos = 0;
    for (int i = 0; tel[i] != '\0'; i++) {
        if (isdigit((unsigned char)tel[i])) digitos++;
        else if (!strchr(" ()-+", tel[i])) return 0;
    }
    return digitos >= 8 && digitos <= 13;
}

/* Converte texto em valor monetario (aceita virgula ou ponto decimal).
 * Retorna 1 se conseguiu e o valor nao e negativo. */
int converterLimite(const char *texto, float *valor) {
    char copia[50];
    char *fim;
    strncpy(copia, texto, sizeof(copia) - 1);
    copia[sizeof(copia) - 1] = '\0';
    for (int i = 0; copia[i]; i++)
        if (copia[i] == ',') copia[i] = '.';
    float v = strtof(copia, &fim);
    if (fim == copia) return 0;
    while (isspace((unsigned char)*fim)) fim++;
    if (*fim != '\0' || v < 0) return 0;
    *valor = v;
    return 1;
}

/* Leitores com validacao. Se 'permiteVazio' for 1, Enter mantem o valor
 * atual (usado na alteracao). */
void lerNome(char *nome, int permiteVazio) {
    char buffer[TAM_NOME];
    while (1) {
        lerTexto(permiteVazio ? "Nome [Enter mantem]: " : "Nome: ", buffer, sizeof(buffer));
        if (textoVazio(buffer)) {
            if (permiteVazio) return;
            printf("ERRO: o nome nao pode ficar em branco.\n");
            continue;
        }
        strcpy(nome, buffer);
        return;
    }
}

void lerTelefone(char *telefone, int permiteVazio) {
    char buffer[TAM_TELEFONE];
    while (1) {
        lerTexto(permiteVazio ? "Telefone [Enter mantem]: " : "Telefone: ", buffer, sizeof(buffer));
        if (textoVazio(buffer) && permiteVazio) return;
        if (!telefoneValido(buffer)) {
            printf("ERRO: telefone invalido. Use de 8 a 13 digitos, ex.: (31) 98888-7777.\n");
            continue;
        }
        strcpy(telefone, buffer);
        return;
    }
}

void lerEmail(char *email, int permiteVazio) {
    char buffer[TAM_EMAIL];
    while (1) {
        lerTexto(permiteVazio ? "E-mail [Enter mantem]: " : "E-mail: ", buffer, sizeof(buffer));
        if (textoVazio(buffer) && permiteVazio) return;
        if (!emailValido(buffer)) {
            printf("ERRO: e-mail invalido. Exemplo valido: nome@dominio.com\n");
            continue;
        }
        strcpy(email, buffer);
        return;
    }
}

void lerLimite(float *limite, int permiteVazio) {
    char buffer[50];
    while (1) {
        lerTexto(permiteVazio ? "Limite de compras R$ [Enter mantem]: "
                              : "Limite de compras R$: ", buffer, sizeof(buffer));
        if (textoVazio(buffer) && permiteVazio) return;
        if (!converterLimite(buffer, limite)) {
            printf("ERRO: limite invalido. Digite um numero maior ou igual a zero, ex.: 1500,00\n");
            continue;
        }
        return;
    }
}

void pausar(void) {
    char lixo[10];
    lerTexto("\nPressione Enter para continuar...", lixo, sizeof(lixo));
}

/* ---------- Persistencia em arquivo ---------- */

void carregarArquivo(Cadastro *cad) {
    cad->total = 0;
    FILE *arq = fopen(ARQUIVO_DADOS, "rb");
    if (arq == NULL) return;   /* primeira execucao: arquivo ainda nao existe */

    if (fread(&cad->total, sizeof(int), 1, arq) != 1 ||
        cad->total < 0 || cad->total > MAX_CLIENTES ||
        fread(cad->clientes, sizeof(Cliente), cad->total, arq) != (size_t)cad->total) {
        printf("AVISO: o arquivo %s esta corrompido. O cadastro sera iniciado vazio.\n", ARQUIVO_DADOS);
        cad->total = 0;
    }
    fclose(arq);
}

int salvarArquivo(const Cadastro *cad) {
    FILE *arq = fopen(ARQUIVO_DADOS, "wb");
    if (arq == NULL) {
        printf("ERRO: nao foi possivel abrir %s para gravacao.\n", ARQUIVO_DADOS);
        return 0;
    }
    int ok = fwrite(&cad->total, sizeof(int), 1, arq) == 1 &&
             fwrite(cad->clientes, sizeof(Cliente), cad->total, arq) == (size_t)cad->total;
    fclose(arq);
    if (!ok) printf("ERRO: falha ao gravar os dados em %s.\n", ARQUIVO_DADOS);
    return ok;
}

/* ---------- Funcoes do CRUD ---------- */

/* Retorna o indice do cliente com o CPF informado ou -1 se nao existir. */
int buscarPorCPF(const Cadastro *cad, const char *cpf) {
    for (int i = 0; i < cad->total; i++)
        if (strcmp(cad->clientes[i].cpf, cpf) == 0) return i;
    return -1;
}

void formatarCPF(const char *cpf, char *saida) {
    sprintf(saida, "%.3s.%.3s.%.3s-%.2s", cpf, cpf + 3, cpf + 6, cpf + 9);
}

void exibirCliente(const Cliente *c) {
    char cpfFmt[15];
    formatarCPF(c->cpf, cpfFmt);
    printf("CPF.............: %s\n", cpfFmt);
    printf("Nome............: %s\n", c->nome);
    printf("Telefone........: %s\n", c->telefone);
    printf("E-mail..........: %s\n", c->email);
    printf("Limite de compras: R$ %.2f\n", c->limiteCompras);
}

/* C - Create */
void inserirCliente(Cadastro *cad) {
    printf("\n=== INSERIR CLIENTE ===\n");
    if (cad->total >= MAX_CLIENTES) {
        printf("ERRO: cadastro cheio (maximo de %d clientes).\n", MAX_CLIENTES);
        return;
    }

    Cliente novo;
    lerCPF(novo.cpf);
    if (buscarPorCPF(cad, novo.cpf) != -1) {
        printf("ERRO: ja existe um cliente cadastrado com este CPF. Inclusao cancelada.\n");
        return;
    }
    lerNome(novo.nome, 0);
    lerTelefone(novo.telefone, 0);
    lerEmail(novo.email, 0);
    lerLimite(&novo.limiteCompras, 0);

    cad->clientes[cad->total] = novo;
    cad->total++;
    if (salvarArquivo(cad))
        printf("\nCliente cadastrado com sucesso!\n");
}

/* R - Read (todos) */
void listarClientes(const Cadastro *cad) {
    printf("\n=== CLIENTES CADASTRADOS ===\n");
    if (cad->total == 0) {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }
    printf("%-14s  %-25s  %-16s  %-25s  %12s\n",
           "CPF", "Nome", "Telefone", "E-mail", "Limite (R$)");
    printf("--------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < cad->total; i++) {
        const Cliente *c = &cad->clientes[i];
        char cpfFmt[15];
        formatarCPF(c->cpf, cpfFmt);
        printf("%-14s  %-25.25s  %-16.16s  %-25.25s  %12.2f\n",
               cpfFmt, c->nome, c->telefone, c->email, c->limiteCompras);
    }
    printf("\nTotal: %d cliente(s).\n", cad->total);
}

/* R - Read (por CPF) */
void pesquisarCliente(const Cadastro *cad) {
    char cpf[TAM_CPF];
    printf("\n=== PESQUISAR CLIENTE POR CPF ===\n");
    if (cad->total == 0) {
        printf("ERRO: nenhum cliente cadastrado.\n");
        return;
    }
    lerCPF(cpf);
    int i = buscarPorCPF(cad, cpf);
    if (i == -1) {
        printf("ERRO: cliente com este CPF nao encontrado.\n");
        return;
    }
    printf("\n");
    exibirCliente(&cad->clientes[i]);
}

/* U - Update (CPF nao pode ser alterado) */
void alterarCliente(Cadastro *cad) {
    char cpf[TAM_CPF];
    printf("\n=== ALTERAR DADOS DO CLIENTE ===\n");
    if (cad->total == 0) {
        printf("ERRO: nenhum cliente cadastrado.\n");
        return;
    }
    lerCPF(cpf);
    int i = buscarPorCPF(cad, cpf);
    if (i == -1) {
        printf("ERRO: cliente com este CPF nao encontrado.\n");
        return;
    }

    printf("\nDados atuais:\n");
    exibirCliente(&cad->clientes[i]);
    printf("\nInforme os novos dados (o CPF nao pode ser alterado).\n");
    printf("Pressione Enter sem digitar nada para manter o valor atual.\n\n");

    Cliente alterado = cad->clientes[i];   /* copia: CPF permanece o mesmo */
    lerNome(alterado.nome, 1);
    lerTelefone(alterado.telefone, 1);
    lerEmail(alterado.email, 1);
    lerLimite(&alterado.limiteCompras, 1);

    cad->clientes[i] = alterado;
    if (salvarArquivo(cad)) {
        printf("\nDados alterados com sucesso!\n\n");
        exibirCliente(&cad->clientes[i]);
    }
}

/* D - Delete */
void excluirCliente(Cadastro *cad) {
    char cpf[TAM_CPF];
    char resposta[10];
    printf("\n=== EXCLUIR CLIENTE ===\n");
    if (cad->total == 0) {
        printf("ERRO: nenhum cliente cadastrado.\n");
        return;
    }
    lerCPF(cpf);
    int i = buscarPorCPF(cad, cpf);
    if (i == -1) {
        printf("ERRO: cliente com este CPF nao encontrado.\n");
        return;
    }

    printf("\n");
    exibirCliente(&cad->clientes[i]);
    lerTexto("\nConfirma a exclusao deste cliente? (S/N): ", resposta, sizeof(resposta));
    if (toupper((unsigned char)resposta[0]) != 'S') {
        printf("Exclusao cancelada.\n");
        return;
    }

    /* desloca os clientes seguintes uma posicao para tras */
    for (int j = i; j < cad->total - 1; j++)
        cad->clientes[j] = cad->clientes[j + 1];
    cad->total--;

    if (salvarArquivo(cad))
        printf("Cliente excluido com sucesso!\n");
}

/* ---------- Menu principal ---------- */

int lerOpcao(void) {
    char buffer[10];
    lerTexto("Escolha uma opcao: ", buffer, sizeof(buffer));
    if (strlen(buffer) != 1 || !isdigit((unsigned char)buffer[0])) return -1;
    return buffer[0] - '0';
}

int main(void) {
    static Cadastro cadastro;   /* static: evita estourar a pilha */
    int opcao;

    carregarArquivo(&cadastro);

    do {
        printf("\n========================================\n");
        printf("         CADASTRO DE CLIENTES\n");
        printf("========================================\n");
        printf(" 1 - Inserir cliente\n");
        printf(" 2 - Consultar todos os clientes\n");
        printf(" 3 - Pesquisar cliente por CPF\n");
        printf(" 4 - Alterar dados de um cliente\n");
        printf(" 5 - Excluir cliente\n");
        printf(" 0 - Sair\n");
        printf("----------------------------------------\n");
        opcao = lerOpcao();

        switch (opcao) {
            case 1: inserirCliente(&cadastro);   pausar(); break;
            case 2: listarClientes(&cadastro);   pausar(); break;
            case 3: pesquisarCliente(&cadastro); pausar(); break;
            case 4: alterarCliente(&cadastro);   pausar(); break;
            case 5: excluirCliente(&cadastro);   pausar(); break;
            case 0: printf("Encerrando o programa...\n"); break;
            default: printf("ERRO: opcao invalida. Digite um numero de 0 a 5.\n");
        }
    } while (opcao != 0);

    return 0;
}
