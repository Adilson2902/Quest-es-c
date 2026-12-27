#include <iostream>
#include <string>

int main() {
    std::string nome;
    std::cout << "Digite seu nome:\n";
    if (!std::getline(std::cin, nome) || nome.empty()) return 1;
    // Mantém juntos os bytes de continuação de cada caractere UTF-8.
    for (std::size_t i = 0; i < nome.size(); ++i) {
        if (i && (static_cast<unsigned char>(nome[i]) & 0xc0) != 0x80) std::cout << '\n';
        std::cout << nome[i];
    }
    std::cout << '\n';
}
