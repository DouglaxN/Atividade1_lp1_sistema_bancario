
# 🏦 Sistema de Contas Bancárias em C++

Este projeto implementa um **modelo orientado a objetos** para simular operações bancárias básicas — criação de clientes e contas, depósitos, saques e transferências — utilizando **conceitos fundamentais de POO em C++** (encapsulamento, construtores, sobrecarga e validação).

---

## ⚙️ Estrutura do Projeto

```

banco.cpp        # Código-fonte principal (Cliente + ContaBancaria + main)
README.md        # Documentação do projeto

```

---

## 🧱 Classes Principais

### 🧍 `Cliente`
Representa o titular da conta.

| Atributo | Tipo | Descrição |
|-----------|------|------------|
| `nome` | `string` | Nome completo do cliente |
| `cpf` | `string` | CPF do cliente |

**Métodos principais**
- `Cliente(string nome, string cpf)` → construtor com inicialização direta.  
- `getNome()` e `getCpf()` → acesso aos atributos (somente leitura).

---

### 💳 `ContaBancaria`
Responsável por gerenciar operações financeiras de uma conta.

| Atributo | Tipo | Descrição |
|-----------|------|------------|
| `numero` | `int` | Número da conta |
| `saldo` | `double` | Valor atual da conta |
| `titular` | `Cliente` | Objeto Cliente associado |

**Métodos principais**
- `depositar(double valor)` → adiciona saldo, valida valor positivo.  
- `sacar(double valor)` → remove saldo, valida valor e saldo suficiente.  
- `transferir(double valor, ContaBancaria& destino)` → transfere valor para uma conta.  
- `transferir(double valor, ContaBancaria& destino1, ContaBancaria& destino2)` → transfere valor dividido igualmente entre duas contas.  
- `exibirSaldo()` → mostra saldo atual formatado.  
- `exibirInformacoes()` → exibe dados completos do titular e saldo.

---

## 🧠 Conceitos de Programação Aplicados

| Conceito | Descrição |
|-----------|------------|
| **Encapsulamento** | Atributos privados, acessados apenas por métodos públicos. |
| **Construtores** | Inicializam objetos com parâmetros obrigatórios. |
| **Sobrecarga** | `transferir` tem duas versões: para uma ou duas contas destino. |
| **Validação** | Impede operações inválidas (valor ≤ 0 ou saldo insuficiente). |
| **Formatação** | `iomanip` garante exibição com 2 casas decimais. |

---

## 📊 Diagrama UML (texto)

```

┌────────────────────────┐
│        Cliente         │
├────────────────────────┤
│ - nome: string         │
│ - cpf: string          │
├────────────────────────┤
│ + getNome(): string    │
│ + getCpf(): string     │
└────────────────────────┘
▲
│ (1)
│
│ (agregação)
▼
┌────────────────────────────────────┐
│          ContaBancaria             │
├────────────────────────────────────┤
│ - numero: int                      │
│ - saldo: double                    │
│ - titular: Cliente                 │
├────────────────────────────────────┤
│ + depositar(valor: double): void   │
│ + sacar(valor: double): void       │
│ + transferir(valor, destino): void │
│ + transferir(valor, d1, d2): void  │
│ + exibirSaldo(): void              │
│ + exibirInformacoes(): void        │
└────────────────────────────────────┘

```

💡 *A classe `ContaBancaria` contém um objeto `Cliente`, representando uma relação de **agregação 1:1** (cada conta pertence a um cliente).*

---

## 🧩 Lógica de Transferência Dupla

Ao transferir para **duas contas**, o valor é convertido em **centavos inteiros** antes de dividir, garantindo exatidão.  
Isso evita erros de arredondamento com valores decimais (`double`).

Exemplo:
```

300 reais → 30000 centavos
Cada conta recebe 15000 centavos = R$150,00

````

---

## 🚀 Execução do Programa

### 💻 Compilação

No macOS ou Linux:
```bash
clang++ -std=c++17 -Wall -Wextra -O2 banco.cpp -o banco
````

No Windows (ou Linux com g++):

```bash
g++ -std=c++17 -Wall -Wextra -O2 banco.cpp -o banco
```

---

### ▶️ Execução

```bash
./banco
```

---

## 📈 Exemplo de Saída

```
Saldo da conta 1001: R$ 1000.00
Transferência de R$ 200.00 feita da conta 1001 para a conta 1002
Transferência de R$ 150.00 para a conta 1002 e R$ 150.00 para a conta 1003 feita da conta 1001

Titular: Ana (CPF: 111.111.111-11)
Conta: 1001 | Saldo: R$ 500.00

Titular: Bruno (CPF: 222.222.222-22)
Conta: 1002 | Saldo: R$ 350.00

Titular: Carla (CPF: 333.333.333-33)
Conta: 1003 | Saldo: R$ 150.00
```

---

## 🧩 Possíveis Extensões

* Histórico de transações (`Transacao`)
* Tipos de conta (corrente, poupança, investimento)
* Persistência de dados (JSON, CSV ou banco de dados)
* Interface CLI interativa
* Validação automática de CPF

---

## 👨🏻‍💻 Autor

**Douglas Silva**
📧 *Desenvolvimento e modelagem orientada a objetos em C++.*
📘 *Projeto acadêmico — demonstração de POO, boas práticas e clareza de código.*

---
