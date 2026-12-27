#include <algorithm>
#include <iomanip>
#include <iostream>

int main() {
    int idades[3], quantidade = 0;
    double soma = 0;
    for (auto& idade : idades) {
        char sexo;
        int filhos;
        double salario;
        std::cout << "Sexo (f/m), idade, filhos e salário: ";
        if (!(std::cin >> sexo >> idade >> filhos >> salario)
                || idade < 0 || filhos < 0 || salario < 0) return 1;
        soma += salario;
        if ((sexo == 'f' || sexo == 'F') && filhos >= 3 && salario <= 500) ++quantidade;
    }
    auto extremos = std::minmax_element(idades, idades + 3);
    std::cout << std::fixed << std::setprecision(2) << "Média salarial: " << soma / 3
              << "\nIdades de " << *extremos.first << " a " << *extremos.second
              << "\nMulheres com 3 ou mais filhos e salário até 500: " << quantidade << '\n';
}
