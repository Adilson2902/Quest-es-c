#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    int opcao;
    double altura;
    {
        std::cout << "Altura em metros e fórmula (1 ou 2): ";
        if (!(std::cin >> altura >> opcao)) return 1;
        if ((opcao != 1 && opcao != 2) || !std::isfinite(altura) || altura <= 0) return 1;
        double valor = opcao == 1 ? 72.7 * altura - 58 : 62.1 * altura - 44.7;
        if (!std::isfinite(valor)) return 1;
        std::cout << "Resultado do exercício: " << std::fixed << std::setprecision(2) << valor << '\n';
    }
}
