#include <iostream>

long long segundostotal(int h, int m, int s) {
    return h*3600LL + m*60 + s;
}
int main() {
    int h, m, s;
    std::cout << "Duração em horas, minutos e segundos: ";
    if (!(std::cin >> h >> m >> s) || h < 0 || m < 0 || m > 59 || s < 0 || s > 59) return 1;
    std::cout << "Segundos: " << segundostotal(h,m,s) << '\n';
}
