# Cadastro de Clientes — CRUD em C

Programa de terminal que controla um cadastro de clientes com as quatro operações de um CRUD: **C**reate (criar), **R**ead (ler), **U**pdate (atualizar) e **D**elete (apagar).

## Funcionalidades

| Opção | Operação |
|---|---|
| 1 | Inserir um cliente no cadastro |
| 2 | Consultar todos os clientes cadastrados |
| 3 | Pesquisar os dados de um cliente pelo CPF |
| 4 | Alterar os dados de um cliente (o CPF não pode ser alterado) |
| 5 | Excluir um cliente do cadastro (com confirmação) |
| 0 | Sair |

Cada cliente tem **CPF, nome, telefone de contato, e-mail e limite de compras**.

## Regras e validações

- Não permite cadastrar dois clientes com o mesmo CPF.
- Na pesquisa, na alteração e na exclusão, o cliente é localizado pelo CPF. Apertar Enter sem digitar nada no CPF cancela a operação e volta ao menu.
- Na alteração, um menu permite escolher qual dado mudar (nome, telefone, e-mail ou limite). O CPF não aparece nesse menu, então não pode ser alterado.
- Na exclusão e ao sair, o programa pede confirmação (S/N).
- O programa avisa o erro e pede de novo quando:
  - o CPF não tem 11 números (pode ser digitado com ou sem ponto e traço);
  - os dígitos verificadores do CPF não conferem, ou todos os números são iguais;
  - o CPF já está cadastrado ou não é encontrado;
  - o nome está vazio ou tem números;
  - o telefone tem caracteres inválidos ou não tem de 8 a 13 números;
  - o e-mail tem espaços, não tem exatamente um `@`, ou não tem um `.` no domínio;
  - o limite de compras não é número ou está fora da faixa de 0 a 1.000.000 (aceita vírgula ou ponto decimal);
  - a opção do menu não existe (inclusive letras ou números seguidos de letras);
  - a resposta de confirmação não é S nem N.
- Também avisa quando o cadastro está vazio ou cheio (máximo de 100 clientes), quando o texto digitado passa do tamanho máximo, quando não é possível gravar o arquivo, e quando o arquivo de dados está corrompido.

## Organização do código

- **Registro (`struct`):** `struct Cliente` guarda os dados de um cliente. Os clientes ficam no vetor `cadastro`, e a variável `qtd` diz quantos estão cadastrados.
- **Funções:** cada operação do CRUD tem a sua (`cadastrarCliente`, `consultarTodos`, `consultarPorCPF`, `editarCliente`, `removerCliente`), além de funções de leitura, validação, busca e gravação.
- **Arquivo:** os dados são gravados no arquivo de texto `clientes.txt` a cada alteração e lidos quando o programa abre. A primeira linha guarda a quantidade de clientes, e depois vem um dado por linha.

## Como compilar e executar

Requer um compilador C (por exemplo, o gcc).

```
gcc cadastro_clientes.c -o cadastro_clientes
./cadastro_clientes
```

No PowerShell do Windows, execute com `.\cadastro_clientes`.
