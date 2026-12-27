#include <iostream>

unsigned long long fatorial(unsigned n) {
    return n < 2 ? 1 : n * fatorial(n - 1);
}

int main() {
    int n;
    std::cout << "Inteiro de 0 a 20: ";
    if (!(std::cin >> n) || n < 0 || n > 20) return 1;
    std::cout << n << "! = " << fatorial(n) << '\n';
}
