#include <iomanip>
#include <iostream>

int main() {
    double preco;
    int codigo;
    std::cout << "Preço e código: ";
    if (!(std::cin >> preco >> codigo) || preco < 0) return 1;
    const int desconto = codigo <= 30 ? 0 : codigo <= 100 ? 10 : 15;
    std::cout << "Desconto de " << desconto << "%\nValor total = "
              << std::fixed << std::setprecision(2) << preco * (1.0 - desconto / 100.0) << '\n';
}
