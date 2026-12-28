#include <iostream>

int main() {
    int matriz[3][5], total = 0;
    std::cout << "Digite os 15 valores da matriz.\n";
    for (auto& linha : matriz) {
        for (int& valor : linha) {
            if (!(std::cin >> valor)) return 1;
            if (valor >= 15 && valor <= 20) ++total;
        }
    }
    std::cout << "Valores entre 15 e 20, inclusive: " << total << '\n';
}
