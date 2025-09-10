#include <iostream>
#include <algorithm>
#include <cstring>

using namespace std;

void ShellSort(int A[], int n)
{
    for (int gap = n / 2; gap >= 1; gap /= 2)
    {
        for (int i = gap; i < n; i++)
        {
            int temp = A[i];
            int j = i - gap;
            while (j >= 0 && A[j] > temp)
            {
                A[j + gap] = A[j];
                j -= gap;
            }
            A[j + gap] = temp;
        }
    }
}

int main()
{
    // int arr[] = {1, 3, 5, 6, 2, 4, 7, 8};

    int arr[] = {9, 12, 3, 1, 13, 72, 92, 4, 99, 5, 3};
    // int arr[] = {11, 13, 7, 12, 16, 9, 24, 5, 10, 3};

    // int arr[] = {7, 6, 5, 4, 3, 2, 1};
    // int arr[] = {1, 2, 3, 4, 5, 6, 7, 8};
    // int arr[] = {20, 10, 30};
    // int arr[] = {4, 3, 2, 4};

    int length = sizeof(arr) / sizeof(int);
    ShellSort(arr, 11);
    // IterativeMergeSort2(arr, length);
    for (int i = 0; i < length; i++)
        cout << arr[i] << ", ";
    // for (int x : arr)
    //     cout << x << ", ";
    cout << endl;
    return 0;
}