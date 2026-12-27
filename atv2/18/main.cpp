#include <iostream>
#include <vector>

int main() {
    std::vector<int> positivos, negativos;
    int zeros = 0;
    std::cout << "Informe 30 inteiros:\n";
    for (int i = 0; i < 30; ++i) {
        int valor;
        if (!(std::cin >> valor)) return 1;
        if (valor > 0) positivos.push_back(valor);
        else if (valor < 0) negativos.push_back(valor);
        else ++zeros;
    }
    std::cout << "Positivos (" << positivos.size() << "):";
    for (int n : positivos) std::cout << ' ' << n;
    std::cout << "\nNegativos (" << negativos.size() << "):";
    for (int n : negativos) std::cout << ' ' << n;
    std::cout << "\nZeros: " << zeros << '\n';
}
