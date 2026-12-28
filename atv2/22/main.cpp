#include <iostream>

bool primo(int n) {
    if (n < 2) return false;
    for (int d=2; d<=n/d; ++d) if (n%d == 0) return false;
    return true;
}
int main() {
    int limite;
    do {
        std::cout << "Limite superior, mínimo 107: ";
        if (!(std::cin >> limite)) return 1;
    } while (limite < 107);
    int encontrados = 0;
    for (int i=100; i<=limite && encontrados<3; ++i) {
        if (primo(i)) { std::cout << i << ' '; ++encontrados; }
    }
    std::cout << '\n';
}
