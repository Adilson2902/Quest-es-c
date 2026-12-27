#include <iostream>

int main() {
    int a = 1, b = 2;
    int* A = &a;
    int* B = &b;
    std::cout << "Valor de A: ";
    if (!(std::cin >> a)) return 1;
    std::cout << "Antes: " << A << " e " << B << '\n';
    B = A;
    std::cout << "Depois: " << A << " e " << B << "\nValor compartilhado: " << *B << '\n';
}
