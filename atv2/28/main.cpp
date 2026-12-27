#include <algorithm>
#include <iostream>

int main() {
    const char* meses[] = {"Janeiro", "Fevereiro", "Março", "Abril", "Maio", "Junho", "Julho",
                           "Agosto", "Setembro", "Outubro", "Novembro", "Dezembro"};
    int maximas[12], minimas[12];
    for (int i = 0; i < 12; ++i) {
        std::cout << meses[i] << " (máxima e mínima): ";
        if (!(std::cin >> maximas[i] >> minimas[i]) || maximas[i] < minimas[i]) return 1;
    }
    const auto maximo = std::max_element(maximas, maximas + 12) - maximas;
    const auto minimo = std::min_element(minimas, minimas + 12) - minimas;
    std::cout << "\nMáxima: " << meses[maximo] << ", " << maximas[maximo]
              << "\nMínima: " << meses[minimo] << ", " << minimas[minimo] << '\n';
}
