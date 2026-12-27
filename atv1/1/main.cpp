#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    const double pi = std::acos(-1.0);
    std::cout << std::fixed << std::setprecision(6);
    for (;;) {
        std::cout << "1 Circunferência | 2 Área da esfera | 3 Volume da esfera | 0 Sair\n";
        int opcao;
        if (!(std::cin >> opcao)) return std::cin.eof() ? 0 : 1;
        if (opcao == 0) return 0;
        if (opcao < 1 || opcao > 3) { std::cerr << "Opção inválida.\n"; continue; }
        double r;
        std::cout << "Raio: ";
        if (!(std::cin >> r) || r < 0) { std::cerr << "Raio inválido.\n"; return 1; }
        if (opcao == 1) std::cout << 2 * pi * r;
        if (opcao == 2) std::cout << 4 * pi * r * r;
        if (opcao == 3) std::cout << 4.0 / 3.0 * pi * r * r * r;
        std::cout << '\n';
    }
}
