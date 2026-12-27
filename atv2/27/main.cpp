#include <algorithm>
#include <iostream>

int main() {
    int lados[3];
    std::cout << "Três lados inteiros: ";
    for (int& lado : lados) if (!(std::cin >> lado)) return 1;
    std::sort(lados, lados + 3);
    if (lados[0] <= 0 || static_cast<long long>(lados[0]) + lados[1] <= lados[2])
        std::cout << "Não formam triângulo.\n";
    else if (lados[0] == lados[2]) std::cout << "Equilátero\n";
    else if (lados[0] == lados[1] || lados[1] == lados[2]) std::cout << "Isósceles\n";
    else std::cout << "Escaleno\n";
}
