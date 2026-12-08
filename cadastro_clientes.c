/*
 * ATIVIDADE TP 2 - CRUD de Cadastro de Clientes
 *
 * CRUD = Create (criar), Read (ler), Update (atualizar) e Delete (apagar).
 *
 * O programa permite:
 *   - Inserir um cliente
 *   - Consultar todos os clientes
 *   - Pesquisar um cliente pelo CPF
 *   - Alterar os dados de um cliente
 *   - Excluir um cliente
 *
 * Os clientes ficam guardados em um vetor de struct e tambem sao salvos
 * no arquivo "clientes.dat", para nao se perderem quando o programa fecha.
 */

#include <stdio.h>    // printf, scanf, arquivos (fopen, fwrite, fread...)
#include <string.h>   // strlen, strcmp, strchr
#include <ctype.h>    // isdigit

// Quantidade maxima de clientes que o cadastro aceita
#define MAX 100

// Registro (struct) com os dados de um cliente
struct Cliente {
    char cpf[12];        // 11 numeros + 1 posicao para o '\0'
    char nome[60];
    char telefone[20];
    char email[60];
    float limite;        // limite de compras em reais
};

// Vetor que guarda todos os clientes e a quantidade cadastrada ate agora
struct Cliente clientes[MAX];
int quantidade = 0;


/* ===================== FUNCOES AUXILIARES ===================== */

// Limpa o que sobrou no teclado (buffer) depois de um scanf.
// Isso evita que um Enter ou uma letra "sobrando" atrapalhe a proxima leitura.
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // so vai lendo e descartando os caracteres ate o fim da linha
    }
}

// Verifica se o CPF tem exatamente 11 caracteres e se todos sao numeros.
// Retorna 1 se for valido e 0 se nao for.
int cpfValido(char cpf[]) {
    int i;

    if (strlen(cpf) != 11) {
        return 0;
    }

    for (i = 0; i < 11; i++) {
        if (!isdigit(cpf[i])) {   // isdigit diz se o caractere e um numero
            return 0;
        }
    }

    return 1;
}

// Verifica se o e-mail tem um '@' e um '.' depois dele.
// Retorna 1 se for valido e 0 se nao for.
int emailValido(char email[]) {
    char *arroba = strchr(email, '@');   // procura o '@' dentro do texto

    if (arroba == NULL) {
        return 0;                        // nao tem '@'
    }
    if (strchr(arroba, '.') == NULL) {
        return 0;                        // nao tem '.' depois do '@'
    }
    return 1;
}

// Procura um cliente pelo CPF no vetor.
// Retorna a posicao dele no vetor, ou -1 se nao encontrar.
int buscarCliente(char cpf[]) {
    int i;

    for (i = 0; i < quantidade; i++) {
        if (strcmp(clientes[i].cpf, cpf) == 0) {   // strcmp devolve 0 quando os textos sao iguais
            return i;
        }
    }

    return -1;
}

// Le um CPF do teclado e so aceita quando ele for valido
void lerCPF(char cpf[]) {
    char texto[30];   // texto maior que o CPF, para caber se o usuario digitar demais

    do {
        printf("CPF (somente numeros): ");
        scanf(" %29[^\n]", texto);   // le a linha inteira (ate o Enter)
        limparBuffer();

        if (cpfValido(texto)) {
            strcpy(cpf, texto);
            return;
        }
        printf("ERRO: CPF invalido! Digite os 11 numeros, sem ponto e sem traco.\n");
    } while (1);
}

// Le nome, telefone, e-mail e limite de um cliente (usado na insercao e na alteracao)
void lerDados(struct Cliente *c) {
    // Nome: o " " antes do % faz o scanf ignorar Enters que sobraram
    printf("Nome: ");
    scanf(" %59[^\n]", c->nome);
    limparBuffer();

    printf("Telefone: ");
    scanf(" %19[^\n]", c->telefone);
    limparBuffer();

    // E-mail: repete enquanto o usuario digitar um e-mail invalido
    do {
        printf("E-mail: ");
        scanf(" %59[^\n]", c->email);
        limparBuffer();

        if (!emailValido(c->email)) {
            printf("ERRO: e-mail invalido! Exemplo: nome@email.com\n");
        }
    } while (!emailValido(c->email));

    // Limite: o scanf devolve 1 quando consegue ler um numero.
    // Se o usuario digitar letras ou um numero negativo, pede de novo.
    int leuNumero;
    do {
        printf("Limite de compras (R$): ");
        leuNumero = scanf("%f", &c->limite);
        limparBuffer();

        if (leuNumero != 1 || c->limite < 0) {
            printf("ERRO: digite um valor numerico maior ou igual a zero (ex: 1500.00).\n");
        }
    } while (leuNumero != 1 || c->limite < 0);
}

// Mostra na tela todos os dados de um cliente
void mostrarCliente(struct Cliente c) {
    printf("CPF.......: %s\n", c.cpf);
    printf("Nome......: %s\n", c.nome);
    printf("Telefone..: %s\n", c.telefone);
    printf("E-mail....: %s\n", c.email);
    printf("Limite....: R$ %.2f\n", c.limite);
}


/* ===================== ARQUIVO ===================== */

// Grava a quantidade e todos os clientes no arquivo "clientes.dat"
void salvarArquivo() {
    FILE *arquivo = fopen("clientes.dat", "wb");   // "wb" = escrever em modo binario

    if (arquivo == NULL) {
        printf("ERRO: nao foi possivel salvar os dados no arquivo!\n");
        return;
    }

    fwrite(&quantidade, sizeof(int), 1, arquivo);                          // primeiro a quantidade
    fwrite(clientes, sizeof(struct Cliente), quantidade, arquivo);         // depois os clientes
    fclose(arquivo);
}

// Le os clientes do arquivo quando o programa comeca
void carregarArquivo() {
    FILE *arquivo = fopen("clientes.dat", "rb");   // "rb" = ler em modo binario

    if (arquivo == NULL) {
        // Arquivo ainda nao existe (primeira vez que o programa roda). Comeca vazio.
        quantidade = 0;
        return;
    }

    fread(&quantidade, sizeof(int), 1, arquivo);

    // Protecao: se o numero lido nao faz sentido, o arquivo esta com problema
    if (quantidade < 0 || quantidade > MAX) {
        printf("AVISO: arquivo de dados com problema. O cadastro vai comecar vazio.\n");
        quantidade = 0;
    } else {
        fread(clientes, sizeof(struct Cliente), quantidade, arquivo);
    }

    fclose(arquivo);
}


/* ===================== OPERACOES DO CRUD ===================== */

// CREATE: insere um novo cliente no cadastro
void inserirCliente() {
    struct Cliente novo;

    printf("\n--- INSERIR CLIENTE ---\n");

    // Verifica se ainda tem espaco no vetor
    if (quantidade == MAX) {
        printf("ERRO: o cadastro esta cheio!\n");
        return;
    }

    lerCPF(novo.cpf);

    // Nao deixa cadastrar o mesmo CPF duas vezes
    if (buscarCliente(novo.cpf) != -1) {
        printf("ERRO: ja existe um cliente com esse CPF!\n");
        return;
    }

    lerDados(&novo);

    // Coloca o novo cliente na proxima posicao livre do vetor
    clientes[quantidade] = novo;
    quantidade++;

    salvarArquivo();
    printf("Cliente cadastrado com sucesso!\n");
}

// READ: mostra todos os clientes cadastrados
void listarClientes() {
    int i;

    printf("\n--- LISTA DE CLIENTES ---\n");

    if (quantidade == 0) {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    for (i = 0; i < quantidade; i++) {
        printf("\nCliente %d:\n", i + 1);
        mostrarCliente(clientes[i]);
    }

    printf("\nTotal de clientes: %d\n", quantidade);
}

// READ: procura e mostra um cliente pelo CPF
void pesquisarCliente() {
    char cpf[12];
    int posicao;

    printf("\n--- PESQUISAR CLIENTE ---\n");

    if (quantidade == 0) {
        printf("ERRO: nenhum cliente cadastrado.\n");
        return;
    }

    lerCPF(cpf);
    posicao = buscarCliente(cpf);

    if (posicao == -1) {
        printf("ERRO: cliente nao encontrado!\n");
    } else {
        printf("\n");
        mostrarCliente(clientes[posicao]);
    }
}

// UPDATE: altera os dados de um cliente (menos o CPF)
void alterarCliente() {
    char cpf[12];
    int posicao;

    printf("\n--- ALTERAR CLIENTE ---\n");

    if (quantidade == 0) {
        printf("ERRO: nenhum cliente cadastrado.\n");
        return;
    }

    // Primeiro procura o cliente pelo CPF
    lerCPF(cpf);
    posicao = buscarCliente(cpf);

    if (posicao == -1) {
        printf("ERRO: cliente nao encontrado!\n");
        return;
    }

    printf("\nDados atuais:\n");
    mostrarCliente(clientes[posicao]);

    // Le os novos dados direto no cliente encontrado.
    // O CPF nao e pedido de novo, entao ele continua o mesmo.
    printf("\nDigite os novos dados (o CPF nao pode ser alterado):\n");
    lerDados(&clientes[posicao]);

    salvarArquivo();
    printf("Dados alterados com sucesso!\n");
}

// DELETE: exclui um cliente do cadastro
void excluirCliente() {
    char cpf[12];
    char resposta;
    int posicao, i;

    printf("\n--- EXCLUIR CLIENTE ---\n");

    if (quantidade == 0) {
        printf("ERRO: nenhum cliente cadastrado.\n");
        return;
    }

    // Procura o cliente pelo CPF
    lerCPF(cpf);
    posicao = buscarCliente(cpf);

    if (posicao == -1) {
        printf("ERRO: cliente nao encontrado!\n");
        return;
    }

    mostrarCliente(clientes[posicao]);

    // Pede confirmacao antes de apagar
    printf("Tem certeza que deseja excluir? (S/N): ");
    scanf(" %c", &resposta);
    limparBuffer();

    if (resposta != 'S' && resposta != 's') {
        printf("Exclusao cancelada.\n");
        return;
    }

    // Para apagar, "puxa" todos os clientes que estao depois dele uma posicao para tras.
    // Assim o cliente excluido e sobrescrito e o vetor nao fica com buraco.
    for (i = posicao; i < quantidade - 1; i++) {
        clientes[i] = clientes[i + 1];
    }
    quantidade--;

    salvarArquivo();
    printf("Cliente excluido com sucesso!\n");
}


/* ===================== PROGRAMA PRINCIPAL ===================== */

int main() {
    int opcao;

    // Carrega os clientes que ja estavam salvos no arquivo
    carregarArquivo();

    // O menu se repete ate o usuario escolher 0 (sair)
    do {
        printf("\n===== CADASTRO DE CLIENTES =====\n");
        printf("1 - Inserir cliente\n");
        printf("2 - Consultar todos os clientes\n");
        printf("3 - Pesquisar cliente por CPF\n");
        printf("4 - Alterar dados de um cliente\n");
        printf("5 - Excluir cliente\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");

        // Se o usuario digitar uma letra, o scanf nao consegue ler e devolve 0.
        // Nesse caso colocamos -1 na opcao para cair no "opcao invalida".
        if (scanf("%d", &opcao) != 1) {
            opcao = -1;
        }
        limparBuffer();

        // Chama a funcao correspondente a opcao escolhida
        switch (opcao) {
            case 1:
                inserirCliente();
                break;
            case 2:
                listarClientes();
                break;
            case 3:
                pesquisarCliente();
                break;
            case 4:
                alterarCliente();
                break;
            case 5:
                excluirCliente();
                break;
            case 0:
                printf("Saindo do programa...\n");
                break;
            default:
                printf("ERRO: opcao invalida! Escolha um numero de 0 a 5.\n");
        }
    } while (opcao != 0);

    return 0;
}
