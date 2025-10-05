#include <iostream>
#include <string>
#include <iomanip>   
#include <cmath>     

using namespace std;

//Classe Cliente: Guarda o nome e o CPF de uma pessoa.
class Cliente {
private:
    string nome;
    string cpf;

public:
    // Construtor: usado para criar o cliente já com nome e CPF
    Cliente(const string& nome, const string& cpf)
        : nome(nome), cpf(cpf) {}

    // Retorna o nome do cliente
    const string& getNome() const { return nome; }

    // Retorna o CPF do cliente
    const string& getCpf() const { return cpf; }
};

//Classe ContaBancaria: Guarda informações de uma conta e permite fazer depósitos, saques e transferências.
class ContaBancaria {
private:
    int numero;
    double saldo;
    Cliente titular;

    // Função que transforma um valor em reais para centavos (para ajudar nas divisões)
    static long doubleParaCentavos(double valor) {
        return static_cast<long>(llround(valor * 100.0));
    }

    // Função que transforma um valor em centavos de volta para reais
    static double centavosParaDouble(long cents) {
        return static_cast<double>(cents) / 100.0;
    }

public:
    // Construtor: cria a conta com número, cliente e saldo (padrão 0.0)
    ContaBancaria(int numero, const Cliente& titular, double saldo = 0.0)
        : numero(numero), saldo(saldo), titular(titular) {}

    // Retorna o número da conta
    int getNumero() const { return numero; }

    // Retorna o saldo atual
    double getSaldo() const { return saldo; }

    // Retorna o titular da conta
    const Cliente& getTitular() const { return titular; }

    // Adiciona dinheiro à conta
    void depositar(double valor) {
        if (valor <= 0.0) {
            cout << "Valor inválido para depósito: R$ " << valor << endl;
            return;
        }
        saldo += valor;
        cout << "Depósito de R$ " << fixed << setprecision(2) << valor
             << " feito na conta " << numero << endl;
    }

    // Retira dinheiro da conta (se tiver saldo suficiente)
    void sacar(double valor) {
        if (valor <= 0.0) {
            cout << "Valor inválido para saque: R$ " << valor << endl;
            return;
        }
        if (valor > saldo) {
            cout << "Saldo insuficiente para saque! Saldo atual: R$ "
                 << fixed << setprecision(2) << saldo << endl;
            return;
        }
        saldo -= valor;
        cout << "Saque de R$ " << fixed << setprecision(2) << valor
             << " realizado na conta " << numero << endl;
    }

    // Transfere um valor para outra conta
    void transferir(double valor, ContaBancaria &destino) {
        if (valor <= 0.0) {
            cout << "Valor inválido para transferência!" << endl;
            return;
        }
        if (valor > saldo) {
            cout << "Saldo insuficiente para transferência!" << endl;
            return;
        }

        saldo -= valor;
        destino.saldo += valor;

        cout << "Transferência de R$ " << fixed << setprecision(2) << valor
             << " feita da conta " << numero
             << " para a conta " << destino.numero << endl;
    }

    // Transfere o valor dividido igualmente entre duas contas
    void transferir(double valor, ContaBancaria &destino1, ContaBancaria &destino2) {
        if (valor <= 0.0) {
            cout << "Valor inválido para transferência!" << endl;
            return;
        }
        if (valor > saldo) {
            cout << "Saldo insuficiente para transferência!" << endl;
            return;
        }

        // Aqui dividimos o valor total em duas partes iguais, usando centavos para evitar erro de arredondamento
        long totalCentavos = doubleParaCentavos(valor);
        long metade1 = totalCentavos / 2;
        long metade2 = totalCentavos - metade1;

        double valor1 = centavosParaDouble(metade1);
        double valor2 = centavosParaDouble(metade2);

        saldo -= (valor1 + valor2);
        destino1.saldo += valor1;
        destino2.saldo += valor2;

        cout << "Transferência de R$ " << fixed << setprecision(2) << valor1
             << " para a conta " << destino1.numero
             << " e R$ " << valor2 << " para a conta " << destino2.numero
             << " feita da conta " << numero << endl;
    }

    // Mostra o saldo atual da conta
    void exibirSaldo() const {
        cout << "Saldo da conta " << numero << ": R$ "
             << fixed << setprecision(2) << saldo << endl;
    }

    // Mostra todas as informações da conta
    void exibirInformacoes() const {
        cout << endl;
        cout << "Titular: " << titular.getNome() << " (CPF: " << titular.getCpf() << ")" << endl;
        cout << "Conta: " << numero << " | Saldo: R$ " << fixed << setprecision(2) << saldo << endl;
    }
};

int main() {
    // Criando os clientes
    Cliente cliente1("Ana", "111.111.111-11");
    Cliente cliente2("Bruno", "222.222.222-22");
    Cliente cliente3("Carla", "333.333.333-33");

    // Criando as contas com os clientes
    ContaBancaria conta1(1001, cliente1, 1000.0);
    ContaBancaria conta2(1002, cliente2);
    ContaBancaria conta3(1003, cliente3);

    // Mostra o saldo inicial da primeira conta
    conta1.exibirSaldo();

    // Ana envia 200 reais para Bruno
    conta1.transferir(200.0, conta2);

    // Ana envia 300 reais divididos entre Bruno e Carla
    conta1.transferir(300.0, conta2, conta3);

    // Mostra o saldo final de cada conta
    conta1.exibirInformacoes();
    conta2.exibirInformacoes();
    conta3.exibirInformacoes();

    return 0;
}
