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
- Na alteração, o programa mostra os dados atuais e pede nome, telefone, e-mail e limite de novo. O CPF não é pedido, então não muda.
- Na exclusão, o programa pede confirmação (S/N) antes de apagar.
- O programa avisa e pede de novo quando:
  - o CPF não tem 11 números (digite sem ponto e sem traço);
  - o e-mail não tem `@` e `.`;
  - o limite de compras é negativo ou não é número (use ponto decimal, ex.: 1500.50).
- Também avisa quando a opção do menu não existe, o cliente não é encontrado, o cadastro está vazio ou cheio (máximo de 100 clientes), ou não é possível salvar o arquivo de dados.

## Organização do código

- **Registro (`struct`):** `struct Cliente` guarda os dados de um cliente. Os clientes ficam no vetor `clientes`, e a variável `quantidade` diz quantos estão cadastrados.
- **Funções:** cada operação do CRUD tem a sua (`inserirCliente`, `listarClientes`, `pesquisarCliente`, `alterarCliente`, `excluirCliente`), além de funções de busca (`buscarCliente`), leitura (`lerCPF`, `lerDados`) e validação (`cpfValido`, `emailValido`).
- **Comentários:** o código tem comentários explicando o que cada parte faz.
- **Persistência:** os dados são gravados no arquivo `clientes.dat` a cada alteração e carregados quando o programa abre.

## Como compilar e executar

Requer um compilador C (por exemplo, o gcc).

```
gcc cadastro_clientes.c -o cadastro_clientes
./cadastro_clientes
```

No PowerShell do Windows, execute com `.\cadastro_clientes`.
