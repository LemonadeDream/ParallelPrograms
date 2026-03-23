#include <iostream>
#include <vector>
#include <chrono>

using namespace std;

int main()
{
    int n = 1 << 22; // 4194304
    int repeat = 100;

    vector<double> a(n);
    double sum = 0.0;

    auto start = chrono::high_resolution_clock::now();

    for (int r = 0; r < repeat; ++r)
    {
        for (int i = 0; i < n; ++i)
        {
            a[i] = 1.0 + (i % 10) * 0.1;
        }

        for (int m = n; m > 1; m /= 2)
        {
            for (int i = 0; i < m / 2; ++i)
            {
                a[i] = a[2 * i] + a[2 * i + 1];
            }
        }

        sum = a[0];
    }

    auto end = chrono::high_resolution_clock::now();
    double elapsed_ms = chrono::duration<double, milli>(end - start).count();

    cout << "===== Tree Reduction Sum =====\n";
    cout << "n            = " << n << "\n";
    cout << "repeat times = " << repeat << "\n";
    cout << "Result       = " << sum << "\n";
    cout << "Total time   = " << elapsed_ms << " ms\n";
    cout << "Average time = " << elapsed_ms / repeat << " ms\n";

    return 0;
}