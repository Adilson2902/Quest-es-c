#include <iostream>
#include <numeric>

int main() {
    int numeros[20];
    std::cout << "Informe 20 inteiros:\n";
    for (int& numero : numeros) if (!(std::cin >> numero)) return 1;
    std::cout << "Soma: " << std::accumulate(numeros, numeros + 20, 0LL) << '\n';
}
