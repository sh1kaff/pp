#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <mpi.h>

using namespace std;

// Утилита для чтения
bool readMatrix(const string& filename, vector<double>& matrix, int& n) {
    ifstream in(filename);
    if (!in.is_open()) return false;
    if (!(in >> n)) return false;
    matrix.assign(n * n, 0.0);
    for (int i = 0; i < n * n; ++i) {
        if (!(in >> matrix[i])) return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (argc < 4) {
        if (rank == 0) cerr << "Usage: " << argv[0] << " <A> <B> <Res>" << endl;
        MPI_Finalize(); return 1;
    }

    int n = 0;
    vector<double> A, B, C;
    
    // Ранг 0 читает файл
    if (rank == 0) {
        int n2;
        if (!readMatrix(argv[1], A, n) || !readMatrix(argv[2], B, n2) || n != n2) {
            cerr << "[Rank 0] Error reading matrices!" << endl;
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
    }

    // Сообщаем всем размер N
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Подготовка векторов распределения (должны быть на ВСЕХ рангах одинаковыми)
    vector<int> sendcounts(size);
    vector<int> displs(size);
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sendcounts[i] = (n / size + (i < (n % size) ? 1 : 0)) * n;
        displs[i] = sum;
        sum += sendcounts[i];
    }

    // Резервируем память под B на всех узлах
    if (rank != 0) B.resize(n * n);
    // Рассылаем B
    MPI_Bcast(B.data(), n * n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // Локальная часть A
    int local_size = sendcounts[rank];
    vector<double> local_A(local_size);
    
    // Рассылаем части A
    MPI_Scatterv(rank == 0 ? A.data() : nullptr, sendcounts.data(), displs.data(), MPI_DOUBLE, 
                 local_A.data(), local_size, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    vector<double> local_C(local_size, 0.0);

    MPI_Barrier(MPI_COMM_WORLD);
    double start = MPI_Wtime();

    // Вычисление
    int rows = local_size / n;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < n; ++j) {
            double tmp = 0;
            for (int k = 0; k < n; ++k) {
                tmp += local_A[i * n + k] * B[k * n + j];
            }
            local_C[i * n + j] = tmp;
        }
    }

    double end = MPI_Wtime();
    double local_time = end - start;
    double max_time;
    MPI_Reduce(&local_time, &max_time, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    // Сбор результата
    if (rank == 0) C.resize(n * n);
    MPI_Gatherv(local_C.data(), local_size, MPI_DOUBLE, 
                rank == 0 ? C.data() : nullptr, sendcounts.data(), displs.data(), MPI_DOUBLE, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        // Оптимизированная запись в файл
        FILE* f = fopen(argv[3], "w");
        if (f) {
            fprintf(f, "%d\n", n);
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    fprintf(f, "%.6f%c", C[i * n + j], (j == n - 1 ? '\n' : ' '));
                }
            }
            fclose(f);
        }

        // Печатаем ТОЛЬКО ОДНО число. 
        // Используем printf и fflush для надежности в MPI
        printf("%.8f\n", max_time);
        fflush(stdout);
    }

    // Ждем, пока ранг 0 закончит вывод, чтобы другие не "шумели" в консоль
    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Finalize();
    return 0;
}