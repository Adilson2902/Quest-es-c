"""Execute com python3 testes.py e um compilador C++14 disponível em CXX."""
import os
import subprocess
import tempfile
from pathlib import Path

CASOS = {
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
            print(item, "OK")
    print(len(CASOS), "programas e", sum(map(len, CASOS.values())), "casos aprovados.")


if __name__ == "__main__":
    testar()
