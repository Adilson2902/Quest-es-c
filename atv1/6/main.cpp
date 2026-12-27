#include <iostream>

int main() {
    std::cout << "Informe as idades. Digite 0 para encerrar.\n";
    double soma = 0;
    unsigned long long total = 0;
    int idade;
    while (std::cin >> idade && idade != 0) {
        if (idade < 0) { std::cerr << "Idade negativa.\n"; return 1; }
        soma += idade;
        ++total;
    }
    if (std::cin.fail() && !std::cin.eof()) return 1;
    if (total == 0) std::cout << "Nenhuma idade informada.\n";
    else std::cout << "Média: " << soma / total << '\n';
}
