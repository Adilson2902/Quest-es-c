#include <iostream>
#include <limits>

int main() {
    int base, expoente;
    std::cout << "Base inteira e expoente não negativo: ";
    if (!(std::cin >> base >> expoente) || expoente < 0) return 1;
    long long valor = 1;
    if (base == -1) valor = expoente%2 ? -1 : 1;
    else if (base == 0) valor = expoente ? 0 : 1;
    else if (base != 1) {
        const long long superior = std::numeric_limits<long long>::max();
        const long long inferior = std::numeric_limits<long long>::min();
        for (int i=0; i<expoente; ++i) {
            if (base > 0 ? valor > superior/base || valor < inferior/base
                         : valor < superior/base || valor > inferior/base) {
                std::cerr << "Resultado fora do intervalo de 64 bits.\n";
                return 1;
            }
            valor *= base;
        }
    }
    std::cout << "Potência: " << valor << '\n';
}
