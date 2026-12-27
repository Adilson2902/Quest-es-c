#include <algorithm>
#include <iomanip>
#include <iostream>

int main() {
    double salarios = 0, filhos = 0, maior = 0;
    unsigned long long total = 0, ate380 = 0;
    int opcao;
    do {
        int idade, sexo, quantidade;
        double salario;
        std::cout << "Idade, sexo (1 ou 2), salário e número de filhos: ";
        if (!(std::cin >> idade >> sexo >> salario >> quantidade) || idade < 0 ||
                (sexo != 1 && sexo != 2) || salario < 0 || quantidade < 0) return 1;
        ++total;
        salarios += salario;
        filhos += quantidade;
        maior = std::max(maior, salario);
        if (salario <= 380) ++ate380;
        std::cout << "1 Encerrar | 0 Continuar: ";
        if (!(std::cin >> opcao) || (opcao != 0 && opcao != 1)) return 1;
    } while (opcao != 1);
    std::cout << std::fixed << std::setprecision(2)
              << "\nMédia salarial: " << salarios / total << "\nMédia de filhos: " << filhos / total
              << "\nMaior salário: " << maior << "\nSalários até 380: " << 100.0 * ate380 / total << "%\n";
}
