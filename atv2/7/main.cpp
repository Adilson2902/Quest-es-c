#include <iostream>

// Mantém a regra original usando uma divisão inteira em tipo mais largo.
long long somatotal(int a, int b) {
    return static_cast<long long>(a) / b == 0 ? 0 : b + 1LL;
}
int main() {
    int a, b;
    std::cout << "Dois inteiros com divisor não nulo: ";
    if (!(std::cin >> a >> b) || b == 0) return 1;
    std::cout << "Resultado: " << somatotal(a,b) << '\n';
}
