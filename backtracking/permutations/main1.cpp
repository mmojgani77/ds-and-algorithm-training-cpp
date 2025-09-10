#include <iostream>
#include <algorithm>

using namespace std;

// int permutations(char *A, int k, int n)
// {
//     if (k == n)
//     {
//         for (int i = 0; i < n; i++)
//         {
//             cout << A[i];
//         }
//         cout << endl;
//         return 1;
//     }

//     int count = 0;
//     for (int i = k; i < n; i++)
//     {
//         swap(A[i], A[k]);
//         count += permutations(A, k + 1, n);
//         swap(A[i], A[k]);
//     }
//     return count;
// }

// int permutations(int k, int n)
// {
//     if (k == n)
//         return 1;

//     int count = 0;

//     for (int i = k; i < n; i++)
//         count += permutations(k + 1, n);

//     return count;
// }

// int permutations(int k)
// {
//     if (k == 0)
//         return 1;

//     int count = 0;

//     for (int i = k; i > 0; i--)
//     {
//         count += permutations(k - 1);
//     }

//     return count;
// }

// int permutations(char *A, bool *selected, int k, int n, char *S)
// {
//     if (k == n)
//     {
//         for (int j = 0; j < n; j++)
//         {
//             cout << S[j];
//         }
//         cout << endl;
//         return 1;
//     }

//     int count = 0;

//     for (int i = 0; i < n; i++)
//     {
//         if (selected[i] == false)
//         {
//             selected[i] = true;
//             S[k] = A[i];
//             count += permutations(A, selected, k + 1, n, S);
//             selected[i] = false;
//         }
//     }

//     return count;
// }

int permutations(char *A, int k, int n)
{
    if (k == n)
    {
        for (int j = 0; j < n; j++)
        {
            cout << A[j];
        }
        cout << endl;
        return 1;
    }

    int count = 0;

    for (int i = k; i < n; i++)
    {
        swap(A[i], A[k]);
        count += permutations(A, k + 1, n);
        swap(A[i], A[k]);
    }

    return count;
}

int main()
{
    const int n = 3;
    char A[n] = {'A', 'B', 'C'};
    bool selected[n] = {false, false, false};
    char S[n] = {'\0', '\0', '\0'};

    cout << endl
         << permutations(A, 0, n);

    // cout << endl
    //      << permutations(A, selected, 0, n, S);

    return 0;
}