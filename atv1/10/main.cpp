#include <iostream>

int main() {
    std::cout << "Digite os 20 inteiros da matriz 4 por 5, linha por linha.\n";
    long long somas[5] = {};
    for (int linha = 0; linha < 4; ++linha) {
        for (auto& soma : somas) {
            int valor;
            if (!(std::cin >> valor)) return 1;
            soma += valor;
        }
    }
    bool algum = false;
    for (int coluna = 0; coluna < 5; ++coluna) {
        if (somas[coluna] > 10) {
            std::cout << "Coluna " << coluna + 1 << ": " << somas[coluna] << '\n';
            algum = true;
        }
    }
    if (!algum) std::cout << "Nenhuma coluna teve soma superior a 10.\n";
}
