#include <iostream>

int main() {
    double valor;
    std::cout << "Informe um valor: ";
    if (!(std::cin >> valor)) return 1;
    double* a = &valor;
    double* b = a;
    std::cout << "Valor: " << *b << "\nEndereço: " << &valor << "\na: " << a << "\nb: " << b
              << "\nBytes do valor: " << sizeof(valor) << "\nBytes de cada ponteiro: "
              << sizeof(a) << " e " << sizeof(b) << '\n';
}
