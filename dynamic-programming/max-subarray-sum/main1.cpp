#include <iostream>

using namespace std;

void solve1(int *A, const int n)
{
    int max = INT_MIN;
    int maxI = -1;
    int maxJ = -1;

    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            int sum = 0;
            for (int k = i; k <= j; k++)
            {
                sum += A[k];
            }

            if (sum > max)
            {
                max = sum;
                maxI = i;
                maxJ = j;
            }
        }
    }

    cout << "solution1 >> i: " << maxI << ", j: " << maxJ << " max : " << max << endl
         << endl;
}

void solve2(int *A, const int n)
{
    int B[n];
    int acc = 0;
    for (int i = 0; i < n; i++)
    {
        acc += A[i];
        B[i] = acc;
    }

    int max = INT_MIN;
    int maxI = -1;
    int maxJ = -1;

    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            int start = i > 0 ? B[i - 1] : 0;
            int end = B[j];
            int sum = end - start;

            if (sum > max)
            {
                max = sum;
                maxI = i;
                maxJ = j;
            }
        }
    }

    cout << "solution2 >> i: " << maxI << ", j: " << maxJ << " max : " << max << endl
         << endl;
}

int main()
{
    const int n = 7;
    int A[n] = {4, -5, 8, -2, -1, 7, -6};

    solve1(A, n);
    solve2(A, n);

    return 0;
}