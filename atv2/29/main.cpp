#include <iomanip>
#include <iostream>

struct Aluno {
    int codigo;
    double notas[4];
};

int main() {
    Aluno turma[2];
    double total = 0;
    for (auto& aluno : turma) {
        std::cout << "Código do aluno e quatro notas: ";
        if (!(std::cin >> aluno.codigo)) return 1;
        for (double& nota : aluno.notas) {
            if (!(std::cin >> nota)) return 1;
            total += nota;
        }
    }
    std::cout << "Média da turma: " << std::fixed << std::setprecision(2) << total / 8 << '\n';
}
