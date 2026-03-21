import numpy as np
import sys

def load_matrix(filename):
    with open(filename, 'r') as f:
        line = f.readline()
        if not line: return None
        n = int(line)
        matrix = np.loadtxt(f)
    return matrix

def verify(file_a, file_b, file_res):
    a = load_matrix(file_a)
    b = load_matrix(file_b)
    cpp_res = load_matrix(file_res)
    
    if cpp_res is None: return False
    
    py_res = np.dot(a, b)
    return np.allclose(cpp_res, py_res, atol=1e-3)

if __name__ == "__main__":
    if len(sys.argv) < 4:
        sys.exit(1)
    if verify(sys.argv[1], sys.argv[2], sys.argv[3]):
        print("[+] Пройдена")
    else:
        print("[-] НЕ пройдена")