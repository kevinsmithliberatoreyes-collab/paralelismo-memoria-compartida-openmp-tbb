#include <iostream>
#include <vector>
#include <omp.h>

int main() {
    const int N = 10000000;
    std::vector<double> A(N, 1.0);
    std::vector<double> B(N, 2.0);
    std::vector<double> C(N, 0.0);

    // Inicio de la región paralela con OpenMP
    #pragma omp parallel for shared(A, B, C) default(none)
    for (int i = 0; i < N; ++i) {
        C[i] = A[i] + B[i];
    }

    std::cout << "Resultado verificado en C[0]: " << C[0] << std::endl;
    std::cout << "Hilos utilizados en la ejecucion: " << omp_get_max_threads() << std::endl;
    return 0;
}

#include <iostream>
#include <vector>
#include <oneapi/tbb.h>

int main() {
    const int N = 10000000;
    std::vector<double> A(N, 1.0);
    std::vector<double> B(N, 2.0);
    std::vector<double> C(N, 0.0);

    // Paralelización utilizando un algoritmo genérico de TBB y expresiones lambda
    tbb::parallel_for(tbb::blocked_range<size_t>(0, N), [&](const tbb::blocked_range<size_t>& r) {
        for (size_t i = r.begin(); i != r.end(); ++i) {
            C[i] = A[i] + B[i];
        }
    });

    std::cout << "Resultado verificado en C[0]: " << C[0] << std::endl;
    return 0;
}
