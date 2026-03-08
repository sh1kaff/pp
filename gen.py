import numpy as np
import sys

def generate_matrix(n, filename):
    matrix = np.random.uniform(-100, 100, (n, n))
    with open(filename, 'w') as f:
        f.write(f"{n}\n")
        np.savetxt(f, matrix, fmt='%.6f')

if __name__ == "__main__":
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 100

    generate_matrix(n, "matrix_a.txt")
    generate_matrix(n, "matrix_b.txt")

    print(f"Сгенерированы 2 {n}x{n} матрицы.")