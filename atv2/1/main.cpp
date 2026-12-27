#include <iostream>
#include <memory>

int main() {
    auto x = std::make_unique<int>();
    std::cout << "Inteiro: ";
    if (!(std::cin >> *x)) return 1;
    std::cout << "Valor: " << *x << "\nEndereço: " << x.get() << '\n';
}
