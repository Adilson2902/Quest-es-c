#include <iostream>

int main() {
    int numero;
    std::cout << "Digite um inteiro.\n";
    if (!(std::cin >> numero)) return 1;
    std::cout << (numero < 0 ? "Negativo" : numero == 0 ? "Neutro" : "Positivo") << '\n';
}
