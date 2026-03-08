import numpy as np
import sys

def load_matrix(filename):
    with open(filename, 'r') as f:
        n = int(f.readline())
        matrix = np.loadtxt(f)
    return matrix

def verify(file_a, file_b, file_res):
    a = load_matrix(file_a)
    b = load_matrix(file_b)
    cpp_res = load_matrix(file_res)
    
    # Вычисляем эталон
    py_res = np.dot(a, b)
    
    # Сравниваем с допуском на ошибку округления
    if np.allclose(cpp_res, py_res, atol=1e-4):
        print("VERIFICATION SUCCESSFUL ✅")
    else:
        print("VERIFICATION FAILED ❌")
        # Вывод максимальной разницы для отладки
        print(f"Max diff: {np.max(np.abs(cpp_res - py_res))}")

if __name__ == "__main__":
    if len(sys.argv) < 4:
        print("Usage: python verify.py <a.txt> <b.txt> <res.txt>")
    else:
        verify(sys.argv[1], sys.argv[2], sys.argv[3])