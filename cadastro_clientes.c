/*
   ATIVIDADE TP 2 - CRUD de Cadastro de Clientes

   CRUD = Create (criar), Read (ler), Update (atualizar) e Delete (apagar)

   O programa deixa o usuario:
   - inserir um cliente
   - consultar todos os clientes
   - pesquisar um cliente pelo CPF
   - alterar os dados de um cliente
   - excluir um cliente

   Os clientes ficam guardados em um vetor de struct e tambem sao
   gravados no arquivo "clientes.txt" para nao sumirem quando o programa fecha.
*/

#include <stdio.h>
#include <string.h>

/* Registro (struct) com os dados de cada cliente */
struct Cliente
{
    char cpf[12];        /* 11 numeros + o '\0' do final */
    char nome[80];
    char telefone[20];
    char email[80];
    float limite;        /* limite de compras em reais */
};

/* Vetor onde ficam os clientes e a quantidade que ja foi cadastrada */
struct Cliente cadastro[100];
int qtd = 0;


/* ----------------- FUNCOES DE APOIO ----------------- */

/* Joga fora o que sobrou digitado no teclado ate o ENTER.
   Usado depois do scanf, que deixa o ENTER "sobrando". */
void limparBuffer()
{
    int c;
    c = getchar();
    while (c != '\n' && c != EOF)
    {
        c = getchar();
    }
}

/* Le uma linha inteira do teclado com fgets.
   O fgets guarda o ENTER no final do texto, entao a gente tira ele.
   Se a pessoa digitou mais do que cabe, o resto e descartado. */
void lerLinha(char texto[], int tamanho)
{
    int fim;
    fgets(texto, tamanho, stdin);
    fim = strlen(texto) - 1;

    if (fim >= 0 && texto[fim] == '\n')
    {
        texto[fim] = '\0';      /* troca o ENTER pelo fim do texto */
    }
    else
    {
        limparBuffer();         /* digitou demais: descarta o que sobrou */
    }
}

/* Confere se o CPF tem 11 caracteres e se todos sao numeros.
   Devolve 1 se estiver certo e 0 se estiver errado. */
int validarCPF(char cpf[])
{
    int i;

    if (strlen(cpf) != 11)
    {
        return 0;
    }

    i = 0;
    while (i < 11)
    {
        if (cpf[i] < '0' || cpf[i] > '9')   /* nao e um numero */
        {
            return 0;
        }
        i = i + 1;
    }

    return 1;
}

/* Confere se o e-mail tem exatamente um '@' e um '.' depois dele.
   Devolve 1 se estiver certo e 0 se estiver errado. */
int validarEmail(char email[])
{
    int i;
    int arrobas = 0;
    int posArroba = -1;
    int temPonto = 0;

    for (i = 0; i < strlen(email); i = i + 1)
    {
        if (email[i] == '@')
        {
            arrobas = arrobas + 1;
            posArroba = i;
        }
        else if (email[i] == '.' && posArroba != -1 && i > posArroba + 1)
        {
            temPonto = 1;   /* achou um ponto depois do '@' */
        }
    }

    /* precisa ter 1 '@' so, algo antes dele e um ponto depois */
    if (arrobas == 1 && posArroba > 0 && temPonto == 1)
    {
        return 1;
    }
    return 0;
}

/* Le o limite de compras e so aceita numero maior ou igual a zero */
float lerLimite()
{
    float valor;
    int leu;

    printf("Limite de compras (R$): ");
    leu = scanf("%f", &valor);     /* scanf devolve 1 quando consegue ler o numero */
    limparBuffer();

    while (leu != 1 || valor < 0)
    {
        printf("Erro: digite um numero maior ou igual a zero (ex: 1500.50).\n");
        printf("Limite de compras (R$): ");
        leu = scanf("%f", &valor);
        limparBuffer();
    }

    return valor;
}

/* Le o e-mail e repete ate a pessoa digitar um e-mail valido */
void lerEmail(char email[], int tamanho)
{
    printf("E-mail: ");
    lerLinha(email, tamanho);

    while (validarEmail(email) == 0)
    {
        printf("Erro: e-mail invalido. Exemplo certo: nome@gmail.com\n");
        printf("E-mail: ");
        lerLinha(email, tamanho);
    }
}

/* Le o nome e nao deixa ficar em branco */
void lerNome(char nome[], int tamanho)
{
    printf("Nome: ");
    lerLinha(nome, tamanho);

    while (strlen(nome) == 0)
    {
        printf("Erro: o nome nao pode ficar vazio.\n");
        printf("Nome: ");
        lerLinha(nome, tamanho);
    }
}

/* Procura o CPF no vetor.
   Devolve a posicao do cliente ou -1 se nao achar. */
int buscarPorCPF(char cpf[])
{
    int i;
    for (i = 0; i < qtd; i = i + 1)
    {
        if (strcmp(cadastro[i].cpf, cpf) == 0)   /* strcmp da 0 quando os textos sao iguais */
        {
            return i;
        }
    }
    return -1;
}

/* Pede um CPF e ja confere se ele e valido.
   Devolve a posicao do cliente, -1 se nao achar, ou -2 se o CPF for invalido. */
int pedirCPFeBuscar(char cpf[], int tamanho)
{
    printf("CPF (so os 11 numeros): ");
    lerLinha(cpf, tamanho);

    if (validarCPF(cpf) == 0)
    {
        printf("Erro: CPF invalido. Digite 11 numeros, sem ponto e sem traco.\n");
        return -2;
    }

    return buscarPorCPF(cpf);
}

/* Mostra na tela os dados do cliente que esta na posicao p */
void imprimirCliente(int p)
{
    printf("CPF ......: %s\n", cadastro[p].cpf);
    printf("Nome .....: %s\n", cadastro[p].nome);
    printf("Telefone .: %s\n", cadastro[p].telefone);
    printf("E-mail ...: %s\n", cadastro[p].email);
    printf("Limite ...: R$ %.2f\n", cadastro[p].limite);
}


/* ----------------- ARQUIVO ----------------- */

/* Grava todos os clientes no arquivo de texto.
   Primeiro vai a quantidade de clientes e depois os dados de cada um,
   um dado por linha. */
void gravarArquivo()
{
    FILE *arq;
    int i;

    arq = fopen("clientes.txt", "w");     /* "w" = escrever (apaga o que tinha) */
    if (arq == NULL)
    {
        printf("Erro: nao foi possivel gravar o arquivo clientes.txt.\n");
        return;
    }

    fprintf(arq, "%d\n", qtd);
    for (i = 0; i < qtd; i = i + 1)
    {
        fprintf(arq, "%s\n", cadastro[i].cpf);
        fprintf(arq, "%s\n", cadastro[i].nome);
        fprintf(arq, "%s\n", cadastro[i].telefone);
        fprintf(arq, "%s\n", cadastro[i].email);
        fprintf(arq, "%.2f\n", cadastro[i].limite);
    }

    fclose(arq);
}

/* Tira o ENTER do final de uma linha lida do arquivo */
void tirarEnterDaLinha(char linha[])
{
    int fim = strlen(linha) - 1;
    if (fim >= 0 && linha[fim] == '\n')
    {
        linha[fim] = '\0';
    }
}

/* Le os clientes que estao no arquivo quando o programa abre */
void lerArquivo()
{
    FILE *arq;
    char linha[100];
    int total;
    int i;

    arq = fopen("clientes.txt", "r");     /* "r" = ler */
    if (arq == NULL)
    {
        return;   /* o arquivo ainda nao existe: e a primeira vez que o programa roda */
    }

    /* primeira linha = quantos clientes tem no arquivo */
    if (fgets(linha, 100, arq) == NULL)
    {
        fclose(arq);
        return;
    }
    sscanf(linha, "%d", &total);

    if (total < 0 || total > 100)
    {
        printf("Aviso: o arquivo clientes.txt esta com problema. Comecando vazio.\n");
        fclose(arq);
        return;
    }

    /* le os 5 dados de cada cliente, na mesma ordem em que foram gravados */
    for (i = 0; i < total; i = i + 1)
    {
        fgets(linha, 100, arq);
        tirarEnterDaLinha(linha);
        strcpy(cadastro[i].cpf, linha);

        fgets(linha, 100, arq);
        tirarEnterDaLinha(linha);
        strcpy(cadastro[i].nome, linha);

        fgets(linha, 100, arq);
        tirarEnterDaLinha(linha);
        strcpy(cadastro[i].telefone, linha);

        fgets(linha, 100, arq);
        tirarEnterDaLinha(linha);
        strcpy(cadastro[i].email, linha);

        fgets(linha, 100, arq);
        sscanf(linha, "%f", &cadastro[i].limite);   /* transforma o texto em numero */
    }

    qtd = total;
    fclose(arq);
}


/* ----------------- OPERACOES DO CRUD ----------------- */

/* CREATE - cadastra um cliente novo */
void cadastrarCliente()
{
    char cpf[30];

    printf("\n>>> CADASTRAR CLIENTE <<<\n");

    if (qtd == 100)
    {
        printf("Erro: o cadastro ja tem 100 clientes, nao cabe mais nenhum.\n");
        return;
    }

    /* pedirCPFeBuscar devolve -1 quando o CPF e valido e ainda nao existe */
    if (pedirCPFeBuscar(cpf, 30) != -1)
    {
        if (validarCPF(cpf) == 1)
        {
            printf("Erro: esse CPF ja esta cadastrado.\n");
        }
        return;
    }

    /* os dados vao direto para a proxima posicao livre do vetor (posicao qtd) */
    strcpy(cadastro[qtd].cpf, cpf);
    lerNome(cadastro[qtd].nome, 80);

    printf("Telefone: ");
    lerLinha(cadastro[qtd].telefone, 20);

    lerEmail(cadastro[qtd].email, 80);
    cadastro[qtd].limite = lerLimite();

    qtd = qtd + 1;      /* so conta o cliente depois que tudo foi preenchido */
    gravarArquivo();

    printf("Cliente cadastrado!\n");
}

/* READ - mostra todos os clientes */
void consultarTodos()
{
    int i;

    printf("\n>>> TODOS OS CLIENTES <<<\n");

    if (qtd == 0)
    {
        printf("O cadastro esta vazio.\n");
        return;
    }

    for (i = 0; i < qtd; i = i + 1)
    {
        printf("\n[Cliente %d]\n", i + 1);
        imprimirCliente(i);
    }

    printf("\nQuantidade de clientes: %d\n", qtd);
}

/* READ - mostra um cliente procurando pelo CPF */
void consultarPorCPF()
{
    char cpf[30];
    int p;

    printf("\n>>> PESQUISAR POR CPF <<<\n");

    p = pedirCPFeBuscar(cpf, 30);

    if (p == -1)
    {
        printf("Erro: nenhum cliente com esse CPF.\n");
    }
    else if (p >= 0)
    {
        printf("\n");
        imprimirCliente(p);
    }
    /* se p for -2 a mensagem de CPF invalido ja apareceu */
}

/* UPDATE - altera um dado do cliente. O CPF nao pode ser mudado. */
void editarCliente()
{
    char cpf[30];
    int p;
    int campo;

    printf("\n>>> ALTERAR CLIENTE <<<\n");

    p = pedirCPFeBuscar(cpf, 30);
    if (p == -1)
    {
        printf("Erro: nenhum cliente com esse CPF.\n");
        return;
    }
    if (p == -2)
    {
        return;
    }

    /* fica perguntando o que alterar ate a pessoa escolher 0 */
    campo = -1;
    while (campo != 0)
    {
        printf("\nDados do cliente:\n");
        imprimirCliente(p);

        printf("\nO que voce quer alterar? (o CPF nao pode ser alterado)\n");
        printf("1- Nome\n");
        printf("2- Telefone\n");
        printf("3- E-mail\n");
        printf("4- Limite de compras\n");
        printf("0- Terminar alteracao\n");
        printf("Opcao: ");

        if (scanf("%d", &campo) != 1)
        {
            campo = -1;     /* digitou letra */
        }
        limparBuffer();

        if (campo == 1)
        {
            lerNome(cadastro[p].nome, 80);
        }
        else if (campo == 2)
        {
            printf("Telefone: ");
            lerLinha(cadastro[p].telefone, 20);
        }
        else if (campo == 3)
        {
            lerEmail(cadastro[p].email, 80);
        }
        else if (campo == 4)
        {
            cadastro[p].limite = lerLimite();
        }
        else if (campo != 0)
        {
            printf("Erro: opcao invalida.\n");
        }

        if (campo >= 1 && campo <= 4)
        {
            gravarArquivo();
            printf("Dado alterado!\n");
        }
    }
}

/* DELETE - apaga um cliente do cadastro */
void removerCliente()
{
    char cpf[30];
    char resposta[10];
    int p;
    int i;

    printf("\n>>> EXCLUIR CLIENTE <<<\n");

    p = pedirCPFeBuscar(cpf, 30);
    if (p == -1)
    {
        printf("Erro: nenhum cliente com esse CPF.\n");
        return;
    }
    if (p == -2)
    {
        return;
    }

    imprimirCliente(p);
    printf("Confirma a exclusao? (S/N): ");
    lerLinha(resposta, 10);

    if (resposta[0] == 'S' || resposta[0] == 's')
    {
        /* cada cliente depois dele anda uma casa para tras,
           assim o excluido some e nao fica buraco no vetor */
        for (i = p; i < qtd - 1; i = i + 1)
        {
            cadastro[i] = cadastro[i + 1];
        }
        qtd = qtd - 1;

        gravarArquivo();
        printf("Cliente excluido!\n");
    }
    else
    {
        printf("O cliente nao foi excluido.\n");
    }
}


/* ----------------- MENU PRINCIPAL ----------------- */

int main()
{
    int escolha = -1;

    lerArquivo();   /* carrega o que ja estava salvo */

    while (escolha != 0)
    {
        printf("\n*********************************\n");
        printf("*     CADASTRO DE CLIENTES      *\n");
        printf("*********************************\n");
        printf("1- Cadastrar cliente\n");
        printf("2- Consultar todos os clientes\n");
        printf("3- Pesquisar cliente pelo CPF\n");
        printf("4- Alterar dados do cliente\n");
        printf("5- Excluir cliente\n");
        printf("0- Sair\n");
        printf("Sua escolha: ");

        /* se digitar letra o scanf nao le nada e devolve 0 */
        if (scanf("%d", &escolha) != 1)
        {
            escolha = -1;
        }
        limparBuffer();

        if (escolha == 1)
        {
            cadastrarCliente();
        }
        else if (escolha == 2)
        {
            consultarTodos();
        }
        else if (escolha == 3)
        {
            consultarPorCPF();
        }
        else if (escolha == 4)
        {
            editarCliente();
        }
        else if (escolha == 5)
        {
            removerCliente();
        }
        else if (escolha == 0)
        {
            printf("Programa encerrado.\n");
        }
        else
        {
            printf("Erro: escolha um numero de 0 a 5.\n");
        }
    }

    return 0;
}
