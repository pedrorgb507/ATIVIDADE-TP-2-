#include <stdio.h>
#include <string.h>

struct Cliente
{
    char cpf[12];
    char nome[80];
    char telefone[20];
    char email[80];
    float limite;
};

struct Cliente cadastro[100];
int qtd = 0;

void limparBuffer()
{
    int c;
    c = getchar();
    while (c != '\n' && c != EOF)
    {
        c = getchar();
    }
}

void lerLinha(char texto[], int tamanho)
{
    int fim;
    int c;

    if (fgets(texto, tamanho, stdin) == NULL)
    {
        texto[0] = '\0';
        return;
    }

    fim = strlen(texto) - 1;
    if (fim >= 0 && texto[fim] == '\n')
    {
        texto[fim] = '\0';
    }
    else
    {
        c = getchar();
        if (c != '\n' && c != EOF)
        {
            limparBuffer();
            printf("Aviso: voce digitou demais, so os primeiros %d caracteres foram usados.\n", tamanho - 1);
        }
    }
}

int textoEmBranco(char texto[])
{
    int i;
    int tam = strlen(texto);

    for (i = 0; i < tam; i = i + 1)
    {
        if (texto[i] != ' ' && texto[i] != '\t')
        {
            return 0;
        }
    }
    return 1;
}

int lerOpcao()
{
    char texto[20];
    int numero;
    char sobra;

    lerLinha(texto, 20);
    if (sscanf(texto, "%d %c", &numero, &sobra) != 1)
    {
        return -1;
    }
    return numero;
}

int separarNumerosCPF(char entrada[], char cpf[])
{
    int i;
    int n = 0;
    int tam = strlen(entrada);

    for (i = 0; i < tam; i = i + 1)
    {
        if (entrada[i] >= '0' && entrada[i] <= '9')
        {
            if (n == 11)
            {
                return 0;
            }
            cpf[n] = entrada[i];
            n = n + 1;
        }
        else if (entrada[i] != '.' && entrada[i] != '-' && entrada[i] != ' ')
        {
            return 0;
        }
    }

    cpf[n] = '\0';
    if (n != 11)
    {
        return 0;
    }
    return 1;
}

int validarCPF(char cpf[])
{
    int i;
    int soma;
    int digito;
    int todosIguais = 1;

    for (i = 1; i < 11; i = i + 1)
    {
        if (cpf[i] != cpf[0])
        {
            todosIguais = 0;
        }
    }
    if (todosIguais == 1)
    {
        return 0;
    }

    soma = 0;
    for (i = 0; i < 9; i = i + 1)
    {
        soma = soma + (cpf[i] - '0') * (10 - i);
    }
    digito = (soma * 10) % 11;
    if (digito == 10)
    {
        digito = 0;
    }
    if (digito != cpf[9] - '0')
    {
        return 0;
    }

    soma = 0;
    for (i = 0; i < 10; i = i + 1)
    {
        soma = soma + (cpf[i] - '0') * (11 - i);
    }
    digito = (soma * 10) % 11;
    if (digito == 10)
    {
        digito = 0;
    }
    if (digito != cpf[10] - '0')
    {
        return 0;
    }

    return 1;
}

int pedirCPF(char cpf[])
{
    char entrada[30];

    while (1)
    {
        printf("CPF (ou ENTER vazio para voltar ao menu): ");
        lerLinha(entrada, 30);

        if (textoEmBranco(entrada) == 1)
        {
            printf("Operacao cancelada.\n");
            return 0;
        }

        if (separarNumerosCPF(entrada, cpf) == 0)
        {
            printf("Erro: o CPF precisa ter 11 numeros (pode usar ponto e traco, ex: 123.456.789-09).\n");
        }
        else if (validarCPF(cpf) == 0)
        {
            printf("Erro: esse CPF nao existe, os digitos verificadores nao conferem.\n");
        }
        else
        {
            return 1;
        }
    }
}

int buscarPorCPF(char cpf[])
{
    int i;
    for (i = 0; i < qtd; i = i + 1)
    {
        if (strcmp(cadastro[i].cpf, cpf) == 0)
        {
            return i;
        }
    }
    return -1;
}

int nomeValido(char nome[])
{
    int i;
    int tam = strlen(nome);

    if (textoEmBranco(nome) == 1)
    {
        printf("Erro: o nome nao pode ficar vazio.\n");
        return 0;
    }

    for (i = 0; i < tam; i = i + 1)
    {
        if (nome[i] >= '0' && nome[i] <= '9')
        {
            printf("Erro: o nome nao pode ter numeros.\n");
            return 0;
        }
    }
    return 1;
}

int telefoneValido(char telefone[])
{
    int i;
    int digitos = 0;
    int tam = strlen(telefone);

    for (i = 0; i < tam; i = i + 1)
    {
        if (telefone[i] >= '0' && telefone[i] <= '9')
        {
            digitos = digitos + 1;
        }
        else if (telefone[i] != ' ' && telefone[i] != '(' && telefone[i] != ')' &&
                 telefone[i] != '-' && telefone[i] != '+')
        {
            printf("Erro: o telefone so pode ter numeros, espaco, parenteses, traco e +.\n");
            return 0;
        }
    }

    if (digitos < 8 || digitos > 13)
    {
        printf("Erro: o telefone precisa ter de 8 a 13 numeros (ex: (31) 98888-7777).\n");
        return 0;
    }
    return 1;
}

int emailValido(char email[])
{
    int i;
    int arrobas = 0;
    int posArroba = -1;
    int temPonto = 0;
    int tam = strlen(email);

    for (i = 0; i < tam; i = i + 1)
    {
        if (email[i] == ' ' || email[i] == '\t')
        {
            printf("Erro: o e-mail nao pode ter espacos.\n");
            return 0;
        }
        if (email[i] == '@')
        {
            arrobas = arrobas + 1;
            posArroba = i;
        }
        else if (email[i] == '.' && posArroba != -1 && i > posArroba + 1 && i < tam - 1)
        {
            temPonto = 1;
        }
    }

    if (arrobas != 1 || posArroba == 0 || temPonto == 0)
    {
        printf("Erro: e-mail invalido. Exemplo certo: nome@gmail.com\n");
        return 0;
    }
    return 1;
}

void lerNome(char nome[], int tamanho)
{
    do
    {
        printf("Nome: ");
        lerLinha(nome, tamanho);
    } while (nomeValido(nome) == 0 && feof(stdin) == 0);
}

void lerTelefone(char telefone[], int tamanho)
{
    do
    {
        printf("Telefone: ");
        lerLinha(telefone, tamanho);
    } while (telefoneValido(telefone) == 0 && feof(stdin) == 0);
}

void lerEmail(char email[], int tamanho)
{
    do
    {
        printf("E-mail: ");
        lerLinha(email, tamanho);
    } while (emailValido(email) == 0 && feof(stdin) == 0);
}

float lerLimite()
{
    char texto[30];
    float valor;
    char sobra;
    int i;
    int tam;

    while (1)
    {
        printf("Limite de compras (R$): ");
        lerLinha(texto, 30);

        if (feof(stdin) != 0)
        {
            return 0;
        }

        tam = strlen(texto);
        for (i = 0; i < tam; i = i + 1)
        {
            if (texto[i] == ',')
            {
                texto[i] = '.';
            }
        }

        if (sscanf(texto, "%f %c", &valor, &sobra) != 1)
        {
            printf("Erro: digite so o numero, sem letras (ex: 1500,50).\n");
        }
        else if (valor >= 0 && valor <= 1000000)
        {
            return valor;
        }
        else
        {
            printf("Erro: o limite tem que ser de 0 ate 1.000.000.\n");
        }
    }
}

int confirmar(char pergunta[])
{
    char resposta[10];

    while (1)
    {
        printf("%s (S/N): ", pergunta);
        lerLinha(resposta, 10);

        if (feof(stdin) != 0)
        {
            return 0;
        }
        if (strcmp(resposta, "S") == 0 || strcmp(resposta, "s") == 0)
        {
            return 1;
        }
        if (strcmp(resposta, "N") == 0 || strcmp(resposta, "n") == 0)
        {
            return 0;
        }
        printf("Erro: responda so com S ou N.\n");
    }
}

void imprimirCliente(int p)
{
    printf("CPF ......: %.3s.%.3s.%.3s-%.2s\n", cadastro[p].cpf, cadastro[p].cpf + 3,
           cadastro[p].cpf + 6, cadastro[p].cpf + 9);
    printf("Nome .....: %s\n", cadastro[p].nome);
    printf("Telefone .: %s\n", cadastro[p].telefone);
    printf("E-mail ...: %s\n", cadastro[p].email);
    printf("Limite ...: R$ %.2f\n", cadastro[p].limite);
}

int gravarArquivo()
{
    FILE *arq;
    int i;

    arq = fopen("clientes.txt", "w");
    if (arq == NULL)
    {
        printf("Erro: nao foi possivel gravar o arquivo clientes.txt. A mudanca ficou so ate fechar o programa.\n");
        return 0;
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
    return 1;
}

int lerCampoArquivo(FILE *arq, char destino[], int tamanho)
{
    char linha[200];
    int fim;

    if (fgets(linha, 200, arq) == NULL)
    {
        return 0;
    }

    fim = strlen(linha) - 1;
    if (fim >= 0 && linha[fim] == '\n')
    {
        linha[fim] = '\0';
        fim = fim - 1;
    }

    if (fim + 1 >= tamanho)
    {
        return 0;
    }

    strcpy(destino, linha);
    return 1;
}

void lerArquivo()
{
    FILE *arq;
    char linha[50];
    int total;
    int i;
    int ok;

    arq = fopen("clientes.txt", "r");
    if (arq == NULL)
    {
        return;
    }

    if (fgets(linha, 50, arq) == NULL || sscanf(linha, "%d", &total) != 1 || total < 0 || total > 100)
    {
        printf("Aviso: o arquivo clientes.txt esta com problema. O cadastro vai comecar vazio.\n");
        fclose(arq);
        return;
    }

    for (i = 0; i < total; i = i + 1)
    {
        ok = lerCampoArquivo(arq, cadastro[i].cpf, 12);
        if (ok == 1 && (strlen(cadastro[i].cpf) != 11 || validarCPF(cadastro[i].cpf) == 0 ||
                        buscarPorCPF(cadastro[i].cpf) != -1))
        {
            ok = 0;
        }
        if (ok == 1)
        {
            ok = lerCampoArquivo(arq, cadastro[i].nome, 80);
        }
        if (ok == 1)
        {
            ok = lerCampoArquivo(arq, cadastro[i].telefone, 20);
        }
        if (ok == 1)
        {
            ok = lerCampoArquivo(arq, cadastro[i].email, 80);
        }
        if (ok == 1)
        {
            ok = 0;
            if (fgets(linha, 50, arq) != NULL && sscanf(linha, "%f", &cadastro[i].limite) == 1)
            {
                ok = 1;
            }
        }

        if (ok == 0)
        {
            printf("Aviso: o arquivo clientes.txt esta com problema. Foram carregados so %d cliente(s).\n", qtd);
            fclose(arq);
            return;
        }

        qtd = qtd + 1;
    }

    fclose(arq);
}

void cadastrarCliente()
{
    char cpf[12];

    printf("\n>>> CADASTRAR CLIENTE <<<\n");

    if (qtd == 100)
    {
        printf("Erro: o cadastro ja tem 100 clientes, nao cabe mais nenhum.\n");
        return;
    }

    if (pedirCPF(cpf) == 0)
    {
        return;
    }

    if (buscarPorCPF(cpf) != -1)
    {
        printf("Erro: ja existe um cliente cadastrado com esse CPF.\n");
        return;
    }

    strcpy(cadastro[qtd].cpf, cpf);
    lerNome(cadastro[qtd].nome, 80);
    lerTelefone(cadastro[qtd].telefone, 20);
    lerEmail(cadastro[qtd].email, 80);
    cadastro[qtd].limite = lerLimite();

    if (feof(stdin) != 0)
    {
        return;
    }

    qtd = qtd + 1;

    if (gravarArquivo() == 1)
    {
        printf("Cliente cadastrado com sucesso!\n");
    }
}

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

void consultarPorCPF()
{
    char cpf[12];
    int p;

    printf("\n>>> PESQUISAR POR CPF <<<\n");

    if (qtd == 0)
    {
        printf("Erro: o cadastro esta vazio.\n");
        return;
    }

    if (pedirCPF(cpf) == 0)
    {
        return;
    }

    p = buscarPorCPF(cpf);
    if (p == -1)
    {
        printf("Erro: nenhum cliente cadastrado com esse CPF.\n");
        return;
    }

    printf("\n");
    imprimirCliente(p);
}

void editarCliente()
{
    char cpf[12];
    int p;
    int campo;

    printf("\n>>> ALTERAR CLIENTE <<<\n");

    if (qtd == 0)
    {
        printf("Erro: o cadastro esta vazio.\n");
        return;
    }

    if (pedirCPF(cpf) == 0)
    {
        return;
    }

    p = buscarPorCPF(cpf);
    if (p == -1)
    {
        printf("Erro: nenhum cliente cadastrado com esse CPF.\n");
        return;
    }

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
        campo = lerOpcao();

        if (feof(stdin) != 0)
        {
            return;
        }

        if (campo == 1)
        {
            lerNome(cadastro[p].nome, 80);
        }
        else if (campo == 2)
        {
            lerTelefone(cadastro[p].telefone, 20);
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
            printf("Erro: opcao invalida, escolha de 0 a 4.\n");
        }

        if (campo >= 1 && campo <= 4)
        {
            if (gravarArquivo() == 1)
            {
                printf("Dado alterado com sucesso!\n");
            }
        }
    }
}

void removerCliente()
{
    char cpf[12];
    int p;
    int i;

    printf("\n>>> EXCLUIR CLIENTE <<<\n");

    if (qtd == 0)
    {
        printf("Erro: o cadastro esta vazio.\n");
        return;
    }

    if (pedirCPF(cpf) == 0)
    {
        return;
    }

    p = buscarPorCPF(cpf);
    if (p == -1)
    {
        printf("Erro: nenhum cliente cadastrado com esse CPF.\n");
        return;
    }

    imprimirCliente(p);

    if (confirmar("Tem certeza que quer excluir esse cliente?") == 0)
    {
        printf("O cliente nao foi excluido.\n");
        return;
    }

    for (i = p; i < qtd - 1; i = i + 1)
    {
        cadastro[i] = cadastro[i + 1];
    }
    qtd = qtd - 1;

    if (gravarArquivo() == 1)
    {
        printf("Cliente excluido com sucesso!\n");
    }
}

int main()
{
    int escolha = -1;

    lerArquivo();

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

        escolha = lerOpcao();

        if (feof(stdin) != 0)
        {
            printf("\nPrograma encerrado.\n");
            escolha = 0;
        }
        else if (escolha == 1)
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
            if (confirmar("Deseja mesmo sair?") == 0)
            {
                escolha = -1;
            }
            else
            {
                printf("Programa encerrado.\n");
            }
        }
        else
        {
            printf("Erro: opcao invalida, escolha um numero de 0 a 5.\n");
        }
    }

    return 0;
}
