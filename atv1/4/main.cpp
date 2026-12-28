#include <iostream>

int main() {
    int valor;
    std::cout << "Número da tabuada: ";
    if (!(std::cin >> valor)) return 1;
    for (int i = 0; i <= 10; ++i)
        std::cout << valor << " x " << i << " = " << 1LL * valor * i << '\n';
}
