#include <iomanip>
#include <iostream>

int main() {
    int n;
    std::cout << "Digite um inteiro de 0 a 100000.\n";
    if (!(std::cin >> n) || n < 0 || n > 100000) return 1;
    // A expressão original usa n fixo em todas as parcelas.
    const double parcela = (1.0*n*n + 1) / (n + 3.0);
    std::cout << std::fixed << std::setprecision(2);
    for (int i=1; i<=n+1; ++i) std::cout << parcela*i << '\n';
}
