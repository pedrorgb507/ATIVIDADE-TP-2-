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
- Na alteração e na exclusão, o cliente é localizado pelo CPF.
- Na alteração, o CPF é mantido. Apertar Enter sem digitar nada mantém o valor atual do campo.
- O programa avisa e pede de novo quando:
  - o CPF não tem 11 dígitos (pontos e traço são opcionais);
  - o nome está em branco;
  - o telefone não tem de 8 a 13 dígitos;
  - o e-mail está em formato inválido;
  - o limite de compras é negativo ou não é número (aceita vírgula ou ponto decimal).
- Também avisa quando o cliente não é encontrado, o cadastro está vazio ou cheio (máximo de 100 clientes), ou há falha ao ler ou gravar o arquivo de dados.

## Organização do código

- **Registros (`struct`):** `Cliente` guarda os dados de um cliente. `Cadastro` guarda o vetor de clientes e a quantidade cadastrada.
- **Funções:** cada operação do CRUD tem a sua (`inserirCliente`, `listarClientes`, `pesquisarCliente`, `alterarCliente`, `excluirCliente`), além de funções de busca, leitura e validação de dados.
- **Persistência:** os dados são gravados no arquivo `clientes.dat` a cada alteração e carregados quando o programa abre.

## Como compilar e executar

Requer um compilador C (por exemplo, o gcc).

```
gcc cadastro_clientes.c -o cadastro_clientes
./cadastro_clientes
```

No PowerShell do Windows, execute com `.\cadastro_clientes`.
