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
- Na alteração, o programa mostra um menu para escolher qual dado mudar (nome, telefone, e-mail ou limite). O CPF não aparece nesse menu, então não pode ser alterado.
- Na exclusão, o programa pede confirmação (S/N) antes de apagar.
- O programa avisa o erro quando:
  - o CPF não tem 11 números (digite sem ponto e sem traço);
  - o CPF já está cadastrado ou não é encontrado;
  - o nome fica em branco;
  - o e-mail não tem um `@` e um `.` depois dele;
  - o limite de compras é negativo ou não é número (use ponto decimal, ex.: 1500.50);
  - a opção do menu não existe;
  - o cadastro está cheio (máximo de 100 clientes) ou o arquivo não pode ser gravado.

## Organização do código

- **Registro (`struct`):** `struct Cliente` guarda os dados de um cliente. Os clientes ficam no vetor `cadastro`, e a variável `qtd` diz quantos estão cadastrados.
- **Funções:** cada operação do CRUD tem a sua (`cadastrarCliente`, `consultarTodos`, `consultarPorCPF`, `editarCliente`, `removerCliente`), além de funções de leitura (`lerLinha`, `lerNome`, `lerEmail`, `lerLimite`), validação (`validarCPF`, `validarEmail`) e busca (`buscarPorCPF`).
- **Arquivo:** os dados são gravados no arquivo de texto `clientes.txt` a cada alteração e lidos quando o programa abre. A primeira linha guarda a quantidade de clientes, e depois vem um dado por linha.
- **Comentários:** o código tem comentários explicando o que cada parte faz.

## Como compilar e executar

Requer um compilador C (por exemplo, o gcc).

```
gcc cadastro_clientes.c -o cadastro_clientes
./cadastro_clientes
```

No PowerShell do Windows, execute com `.\cadastro_clientes`.
