#include <iostream>

long long soma(int n) {
    return n * (n + 1LL) / 2;
}
int main() {
    int n;
    std::cout << "Limite não negativo: ";
    if (!(std::cin >> n) || n < 0) return 1;
    std::cout << "Soma: " << soma(n) << '\n';
}
