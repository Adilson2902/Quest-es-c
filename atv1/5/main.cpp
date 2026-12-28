#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    const double taxas[][2] = {{0.05,0.12}, {0.08,0.15}, {0.10,0.18}};
    std::cout << std::fixed << std::setprecision(2);
    for (;;) {
        int opcao;
        double preco;
        std::cout << "1 Limpeza | 2 Alimentação | 3 Vestuário | 9 Sair\n";
        std::cin >> std::ws;
        if (std::cin.eof()) return 0;
        if (!(std::cin >> opcao)) return 1;
        if (opcao == 9) return 0;
        if (opcao < 1 || opcao > 3) return 1;
        std::cout << "Preço: ";
        if (!(std::cin >> preco) || !std::isfinite(preco) || preco < 0) return 1;
        const double total = preco * (1 + taxas[opcao-1][preco > 25]);
        if (!std::isfinite(total)) return 1;
        std::cout << total << '\n';
    }
}
