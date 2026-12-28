#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    char opcao;
    double altura;
    std::cout << "Fórmula a ou b e altura em metros: ";
    if (!(std::cin >> opcao >> altura) || (opcao != 'a' && opcao != 'b') ||
        !std::isfinite(altura) || altura <= 0) return 1;
    double valor = opcao == 'a' ? 72.7 * altura - 58 : 62.1 * altura - 44.7;
    if (!std::isfinite(valor)) return 1;
    std::cout << "Resultado do exercício: " << std::fixed << std::setprecision(2) << valor << '\n';
}
