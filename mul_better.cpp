#include <iostream>
#include <vector>
#include <chrono>
#include <omp.h>

using namespace std;

int main()
{
    int n = 4096;
    int repeat = 100;

    vector<double> A(n * n);
    vector<double> x(n);
    vector<double> y(n);

    for (int i = 0; i < n; ++i)
    {
        x[i] = 1.0 + i % 10;
        for (int j = 0; j < n; ++j)
        {
            A[i * n + j] = (i + j) * 0.001;
        }
    }

    auto start = chrono::high_resolution_clock::now();

    for (int r = 0; r < repeat; ++r)
    {
        #pragma omp parallel for schedule(static)
        for (int i = 0; i < n; ++i)
        {
            const double *row = &A[i * n];
            double sum = 0.0;

        #pragma omp simd reduction(+ : sum)
            for (int j = 0; j < n; ++j)
            {
                sum += row[j] * x[j];
            }

            y[i] = sum;
        }
    }

    auto end = chrono::high_resolution_clock::now();
    double elapsed_ms = chrono::duration<double, milli>(end - start).count();

    cout << "===== Parallel Matrix-Vector Multiplication =====\n";
    cout << "Matrix size n = " << n << "\n";
    cout << "Repeat times  = " << repeat << "\n";
    cout << "Total time    = " << elapsed_ms << " ms\n";
    cout << "Average time  = " << elapsed_ms / repeat << " ms\n";
    cout << "First 10 results:\n";
    for (int i = 0; i < 10; ++i)
    {
        cout << y[i] << " ";
    }
    cout << "\n";

    return 0;
}