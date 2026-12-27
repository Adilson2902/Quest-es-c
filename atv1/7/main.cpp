#include <iomanip>
#include <iostream>

int main() {
    for (;;) {
        int escolha;
        std::cout << "1 Média simples | 2 Média ponderada | 3 Sair\n";
        if (!(std::cin >> escolha)) return std::cin.eof() ? 0 : 1;
        if (escolha == 3) return 0;
        if (escolha != 1 && escolha != 2) continue;
        std::cout << (escolha == 1 ? "Duas notas: " : "Três pares de nota e peso: ");
        double soma = 0, pesos = 0;
        for (int i = 0; i < (escolha == 1 ? 2 : 3); ++i) {
            double nota, peso = 1;
            if (!(std::cin >> nota)) return 1;
            if (escolha == 2 && (!(std::cin >> peso) || peso < 0)) return 1;
            soma += nota * peso;
            pesos += peso;
        }
        if (pesos == 0) { std::cerr << "Soma de pesos nula.\n"; return 1; }
        std::cout << std::fixed << std::setprecision(2) << soma / pesos << '\n';
    }
}
