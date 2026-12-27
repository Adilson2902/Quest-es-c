#include <iostream>

int main() {
    int n;
    std::cout << "Inteiro de 0 a 20: ";
    if (!(std::cin >> n) || n < 0 || n > 20) return 1;
    unsigned long long resultado = 1;
    for (int i = 2; i <= n; ++i) resultado *= i;
    std::cout << n << "! = " << resultado << '\n';
}
