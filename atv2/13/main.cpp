#include <iostream>

int main() {
    int n;
    std::cout << "Inteiro positivo: ";
    if (!(std::cin >> n) || n < 1) return 1;
    long long soma = 0;
    for (int i = 1; i <= n / i; ++i) {
        if (n % i != 0) continue;
        soma += i;
        if (i != n / i) soma += n / i;
    }
    std::cout << "Soma dos divisores: " << soma << '\n';
}
