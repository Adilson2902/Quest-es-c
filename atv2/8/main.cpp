#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    double raio;
    std::cout << "Raio da esfera: ";
    if (!(std::cin >> raio) || raio < 0) return 1;
    const double volume = 4.0 / 3.0 * std::acos(-1.0) * raio * raio * raio;
    std::cout << "Volume: " << std::fixed << std::setprecision(2) << volume << '\n';
}
