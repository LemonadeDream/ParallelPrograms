#include <iostream>
#include <vector>
#include <chrono>

using namespace std;

int main()
{
    int n = 1 << 22; // 4194304
    int repeat = 100;

    vector<double> a(n);
    for (int i = 0; i < n; ++i)
    {
        a[i] = 1.0 + (i % 10) * 0.1;
    }

    double sum = 0.0;

    auto start = chrono::high_resolution_clock::now();

    for (int r = 0; r < repeat; ++r)
    {
        sum = 0.0;
        for (int i = 0; i < n; ++i)
        {
            sum += a[i];
        }
    }

    auto end = chrono::high_resolution_clock::now();
    double elapsed_ms = chrono::duration<double, milli>(end - start).count();

    cout << "===== Naive Chain Sum =====\n";
    cout << "n            = " << n << "\n";
    cout << "repeat times = " << repeat << "\n";
    cout << "Result       = " << sum << "\n";
    cout << "Total time   = " << elapsed_ms << " ms\n";
    cout << "Average time = " << elapsed_ms / repeat << " ms\n";

    return 0;
}