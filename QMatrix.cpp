#include "QMatrix.h"

int QMatrix::fib(int n)
{
    if (n == 0) return 0;
    else if (n > p + 1) return fib(n - 1) + fib(n - p - 1);
    else if (n > 0 || n == -p) return 1;
    else if (n >= -p + 1) return 0;
    else return fib(n + p + 1) - fib(n + p);
}

void QMatrix::create()
{
    for (int i = 0; i <= p; ++i) {
        for (int j = 0; j <= p; ++j) {
            int k = (i != 0) ? (n - p + i - j) : (n + 1 - j);
            Q[i][j] = fib(k);
        }
    }
}

