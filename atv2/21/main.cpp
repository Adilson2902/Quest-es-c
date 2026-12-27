#include <iostream>

int main() {
    int numeros[15], quantidade = 0;
    std::cout << "Informe 15 inteiros:\n";
    for (int& numero : numeros) if (!(std::cin >> numero)) return 1;
    std::cout << "Pares:";
    for (int numero : numeros) {
        if (numero % 2 == 0) {
            std::cout << ' ' << numero;
            ++quantidade;
        }
    }
    std::cout << "\nQuantidade: " << quantidade << '\n';
}
