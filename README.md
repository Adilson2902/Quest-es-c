# 40 exercícios de programação em C++

**C++ · Algoritmos**

A coleção organiza os problemas por atividade e número. Cada pasta de exercício possui um programa independente com seu próprio ponto de entrada.

## Por onde começar

- [atv1/1/main.cpp](./atv1/1/main.cpp)
- [atv1/2/main.cpp](./atv1/2/main.cpp)
- [atv2/1/main.cpp](./atv2/1/main.cpp)

## Execução local

```bash
g++ -std=gnu++14 atv1/1/main.cpp -o exercicio
./exercicio
```

## Como conferir

No primeiro exercício, escolha a opção 1 e digite raio 1. Compare o resultado com 2π. Para estudar outra questão, troque o caminho do arquivo no comando de compilação e mantenha apenas um `main` por executável.

## Bancada de geometria

Confira áreas e contornos com as dimensões usadas nos exercícios. Compare formas e experimente outra unidade.

Baixe o repositório e abra [o painel local](geometria/index.html) no navegador. O exemplo já vem preenchido. Use uma forma por linha. Exemplos círculo;2 para raio, retângulo;3;4, triângulo;3;4;5, quadrado;4, regular;6;2 para número de lados e lado. Use **Fixar referência**, altere os parâmetros e clique em **Analisar** para comparar os indicadores.

Figuras planas independentes, sem descontar superfícies sobrepostas. Os valores são aproximados e arredondados apenas na saída. Até 500 figuras. A análise roda localmente e não altera a aplicação. Use dados fictícios. O CSV respeita a busca e a ordenação. O JSON inclui toda a entrada e os parâmetros.

Para testar o cálculo com Node.js 18 ou superior, execute `node --test geometria/geometria.test.cjs`.
