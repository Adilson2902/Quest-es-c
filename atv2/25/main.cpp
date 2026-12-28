#include <algorithm>
#include <iostream>
#include <random>

int main() {
    // Uma semente fixa permite repetir a conta com o mesmo compilador.
    std::mt19937 gerador(42);
    int total = 0;
    for (int linha=0; linha<10; ++linha) {
        for (int coluna=0; coluna<10; ++coluna) {
            const int valor = static_cast<int>(gerador() % 120);
            std::cout << valor << ' ';
            if (linha == coluna) total = std::max(total, valor);
        }
        std::cout << '\n';
    }
    std::cout << "Maior elemento da diagonal principal: " << total << '\n';
}
