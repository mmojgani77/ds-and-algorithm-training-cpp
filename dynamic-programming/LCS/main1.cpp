#include <iostream>

using namespace std;

void solve(char *A, char *B, int *S1, int *S2, int n1, int n2)
{
    if (n1 == 0)
    {
        for (int i = 1; i <= 3; i++)
        {
            if (S1[i] == 1)
                cout << A[i];
        }
        cout << endl;
        return;
    }

    S1[n1] = 0;
    solve(A, B, S1, S2, n1 - 1, n2 - 1);
    S1[n1] = 1;
    solve(A, B, S1, S2, n1 - 1, n2 - 1);
}

int LCS(char *A, char *B, int i, int j)
{
    if (i == 0 || j == 0)
        return 0;

    if (A[i] == B[j])
        return LCS(A, B, i - 1, j - 1) + 1;

    int s1 = LCS(A, B, i - 1, j);
    int s2 = LCS(A, B, i, j - 1);

    if (s1 > s2)
        return s1;

    return s2;
}

int main()
{
    char A[] = {0, 'a', 'c', 'e'};
    char B[] = {0, 'a', 'b', 'c', 'd', 'e'};

    int i = 3;
    int j = 5;

    // int S[] = {0, 0, 0, 0};
    // solve(A, S, n);

    cout << LCS(A, B, i, j) << endl;
    return 0;
}