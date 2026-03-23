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

    double s0 = 0.0, s1 = 0.0, s2 = 0.0, s3 = 0.0, sum;

    auto start = chrono::high_resolution_clock::now();

    for (int r = 0; r < repeat; ++r)
    {
        size_t i = 0;

        for (; i + 3 < n; i += 4)
        {
            s0 += a[i];
            s1 += a[i + 1];
            s2 += a[i + 2];
            s3 += a[i + 3];
        }

        double sum = (s0 + s1) + (s2 + s3);

        for (; i < n; ++i)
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