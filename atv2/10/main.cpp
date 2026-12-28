#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    int opcao;
    double altura;
    for (;;) {
        std::cout << "Escolha a fórmula 1 ou 2. Use 3 para sair.\n";
        std::cin >> std::ws;
        if (std::cin.eof()) return 0;
        if (!(std::cin >> opcao)) return 1;
        if (opcao == 3) return 0;
        std::cout << "Altura em metros: ";
        if (!(std::cin >> altura)) return 1;
        if ((opcao != 1 && opcao != 2) || !std::isfinite(altura) || altura <= 0) return 1;
        double valor = opcao == 1 ? 72.7 * altura - 58 : 62.1 * altura - 44.7;
        if (!std::isfinite(valor)) return 1;
        std::cout << "Resultado do exercício: " << std::fixed << std::setprecision(2) << valor << '\n';
    }
}
