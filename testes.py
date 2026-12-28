"""Execute com python3 testes.py e um compilador C++14 disponível em CXX."""
import os
import subprocess
import tempfile
from pathlib import Path

CASOS = {
    '1/3': [('a 2', ['87.40']), ('b 2', ['79.50']), ('c 1', None), ('a -1', None)],
    '1/4': [('2000000000', ['20000000000']), ('abc', None)],
    '1/5': [('1 25 2 30 3 10 9', ['26.25', '34.50', '11.00']), ('1 100', ['112.00']), ('2 -2', None), ('2', None), ('0', None)],
    '1/8': [('-1 0 2 3 4 5', ['Pares (3): 0 2 4', 'Ímpares (3): -1 3 5']), ('1 2', None)],
    '1/9': [('14 15 20 21 0 14 15 20 21 0 14 15 20 21 0 ', ['inclusive: 6']), ('1', None)],
    '2/5': [('0', ['Soma: 0']), ('2147483647', ['2305843008139952128']), ('-1', None)],
    '2/6': [('1 59 59', ['7199']), ('0 60 0', None), ('1 2 -1', None)],
    '2/7': [('1 2', ['Resultado: 0']), ('7 2', ['Resultado: 3']), ('-2147483648 -1', ['Resultado: 0']), ('1 0', None)],
    '2/9': [('-1', ['Negativo']), ('0', ['Neutro']), ('1', ['Positivo']), ('x', None)],
    '2/10': [('2 2', ['79.50']), ('1 0', None), ('abc', None)],
    '2/19': [('2 2', ['79.50']), ('1 0', None), ('abc', None)],
    '2/14': [('2', ['1.00\n2.00\n3.00']), ('-3', None), ('100001', None)],
    '2/15': [('2', ['1.00\n2.00\n3.00']), ('-3', None), ('100001', None)],
    '2/16': [('2 63', None), ('-2 63', ['-9223372036854775808']), ('-2 64', None), ('2 -1', None), ('-1 2147483647', ['Potência: -1']), ('0 0', ['Potência: 1'])],
    '2/22': [('107', ['101 103 107']), ('10 108', ['101 103 107']), ('100', None)],
    '2/25': [('', ['Maior elemento da diagonal principal'])],
    '2/26': [('', ['Soma das linhas 7 a 10'])],

    "1/1": [("1 1 2 1 3 1 0", ["6.283185", "12.566371", "4.188790"]), ("1 -1", None)],
    "1/2": [("100 30", ["100.00"]), ("100 31", ["90.00"]), ("100 101", ["85.00"])],
    "1/6": [("0", ["Nenhuma idade"]), ("14 15 0", ["14.5"])],
    "1/7": [("2 2 1 4 2 6 3 3", ["4.67"]), ("2 2 0 3 0 5 0", None)],
    "1/10": [("1 2 3 4 5 " * 4, ["Coluna 3: 12", "Coluna 5: 20"])],
    "2/1": [("-22", ["Valor: -22"]), ("abc", None)],
    "2/2": [("2.25", ["Valor: 2.25", "Bytes do valor"])],
    "2/3": [("8", ["Valor compartilhado: 8"])],
    "2/4": [("Álvaro " + "x" * 40, ["Á\nl\nv\na\nr\no", "x\nx"])],
    "2/8": [("1", ["4.19"]), ("-1", None)],
    "2/11": [("0", ["0! = 1"]), ("20", ["2432902008176640000"]), ("21", None)],
    "2/12": [("5", ["5! = 120"]), ("-1", None)],
    "2/13": [("36", ["divisores: 91"]), ("1", ["divisores: 1"])],
    "2/17": [("f 27 3 300 m 45 2 400 F 31 0 500", ["400.00", "27 a 45", "500: 1"])],
    "2/18": [("-2 0 3 " * 10, ["Positivos (10)", "Negativos (10)", "Zeros: 10"])],
    "2/20": [("2000000000 " * 20, ["40000000000"])],
    "2/21": [(" ".join(map(str, range(15))), ["Pares: 0 2 4 6 8 10 12 14", "Quantidade: 8"])],
    "2/24": [("30 1 300 1 0 20 2 500 0 0 40 1 700 2 1", ["500.00", "1.00", "700.00", "33.33%"])],
    "2/27": [("3 4 5", ["Escaleno"]), ("1 2 3", ["Não formam"])],
    "2/28": [("-8 -12 " * 11 + "-5 -16", ["Dezembro, -5", "Dezembro, -16"])],
    "2/29": [("17 2 4 6 8 23 4 6 8 10", ["6.00"])],
}


def testar():
    raiz = Path(__file__).resolve().parent
    with tempfile.TemporaryDirectory() as pasta:
        executavel = Path(pasta) / ("exercicio.exe" if os.name == "nt" else "exercicio")
        for item, casos in CASOS.items():
            arquivo = raiz / ("atv" + item) / "main.cpp"
            flags = ["-std=c++14", "-Wall", "-Wextra", "-pedantic-errors", "-Werror"]
            if os.getenv("SANITIZERS") == "1":
                flags.extend(["-fsanitize=address,undefined", "-no-pie"])
            subprocess.run([os.getenv("CXX", "g++"), *flags, str(arquivo), "-o", str(executavel)], check=True)
            for entrada, esperado in casos:
                proc = subprocess.run([str(executavel)], input=entrada + "\n", encoding="utf-8",
                                      capture_output=True, timeout=3)
                status = 1 if esperado is None else 0
                if (proc.returncode != status or "runtime error:" in proc.stderr
                        or "AddressSanitizer" in proc.stderr
                        or not all(trecho in proc.stdout for trecho in esperado or [])):
                    raise AssertionError((item, entrada, proc.returncode, proc.stdout, proc.stderr))
                if item in ("2/25", "2/26"):
                    linhas = proc.stdout.splitlines()
                    matriz = [list(map(int, linha.split())) for linha in linhas[:10]]
                    referencia = (max(matriz[i][i] for i in range(10)) if item == "2/25"
                                  else sum(map(sum, matriz[6:])))
                    if int(linhas[-1].split()[-1]) != referencia:
                        raise AssertionError((item, referencia, proc.stdout))
            print(item, "OK")
    print(len(CASOS), "programas e", sum(map(len, CASOS.values())), "casos aprovados.")


if __name__ == "__main__":
    testar()
