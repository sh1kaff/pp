import subprocess, os, sys, time

SIZES = [200, 400, 800, 1200, 1600, 2000]
PROCS = [1, 2, 4]
PYTHON = sys.executable

def run(cmd):
    p = subprocess.run(cmd, shell=True, capture_output=True, text=True)
    return p.stdout.strip(), p.stderr.strip(), p.returncode

def main():
    # Проверка типа MPI
    v_out, _, _ = run("mpiexec --version")
    is_openmpi = "Open MPI" in v_out
    flag = "--oversubscribe" if is_openmpi else ""
    
    print("Компиляция...")
    run("mpic++ -O3 main_mpi.cpp -o matrix_mult_mpi")

    print("| Размер (N) | Процессов | Время (сек) | Верификация |")
    print("|------------|-----------|-------------|-------------|")

    for n in SIZES:
        run(f"{PYTHON} gen.py {n}")
        time.sleep(0.1)
        
        for p in PROCS:
            cmd = f"mpiexec {flag} -n {p} ./matrix_mult_mpi matrix_a.txt matrix_b.txt res.txt"
            stdout, stderr, code = run(cmd)
            
            if code != 0 or not stdout:
                exec_time = "Error"
                verif = "Crash"
            else:
                # ГЛАВНОЕ ИСПРАВЛЕНИЕ: берем только первую строку вывода
                # Это уберет дублирование чисел в таблице
                exec_time = stdout.split('\n')[0].strip()
                
                v_out, _, _ = run(f"{PYTHON} verify.py matrix_a.txt matrix_b.txt res.txt")
                verif = "Пройдена" if "[+]" in v_out else "Ошибка"
            
            print(f"| {n:<10} | {p:<9} | {exec_time:<11} | {verif:<11} |")

    # Чистка
    for f in ["matrix_a.txt", "matrix_b.txt", "res.txt", "matrix_mult_mpi"]:
        if os.path.exists(f): os.remove(f)

if __name__ == "__main__":
    main()