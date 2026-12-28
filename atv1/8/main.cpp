#include <iostream>
#include <vector>

int main() {
    std::vector<int> pares, impares;
    std::cout << "Digite seis inteiros.\n";
    for (int i=0; i<6; ++i) {
        int valor;
        if (!(std::cin >> valor)) return 1;
        (valor % 2 == 0 ? pares : impares).push_back(valor);
    }
    std::cout << "Pares (" << pares.size() << "):";
    for (int n : pares) std::cout << ' ' << n;
    std::cout << "\nÍmpares (" << impares.size() << "):";
    for (int n : impares) std::cout << ' ' << n;
    std::cout << '\n';
}
