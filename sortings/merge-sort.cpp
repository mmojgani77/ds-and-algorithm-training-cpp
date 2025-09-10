#include <iostream>
#include <algorithm>
#include <cstring>

using namespace std;

void Merge(int arr[], int l, int mid, int h)
{
    int size = h - l + 1;
    int *B = new int[size];
    int i = l;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= h)
    {
        if (arr[i] < arr[j])
            B[k++] = arr[i++];
        else
            B[k++] = arr[j++];
    }

    for (; i <= mid; i++)
        B[k++] = arr[i];

    for (; j <= h; j++)
        B[k++] = arr[j];

    for (i = l, k = 0; i <= h; i++, k++)
        arr[i] = B[k];

    delete[] B;
}

// void IterativeMergeSort(int arr[], int length)
// {
//     int p;
//     for (p = 2; p <= length; p *= 2)
//     {
//         for (int i = 0; i + p <= length; i += p)
//         {
//             int l = i;
//             int h = i + p;
//             int mid = l + p / 2;
//             Merge(arr, l, mid, h);
//         }
//     }

//     if (p / 2 < length)
//         Merge(arr, 0, p / 2, length);
// }

void RMergeSort(int arr[], int start, int end)
{
    if (start >= end)
        return;
    int mid = (end + start) / 2;
    RMergeSort(arr, start, mid);
    RMergeSort(arr, mid + 1, end);
    Merge(arr, start, mid, end);
}

void IterativeMergeSort2(int arr[], int length)
{
    int size, l, mid, h;
    for (size = 2; size < length; size *= 2)
    {
        for (int left = 0; left < length - 1; left += 2 * size)
        {
            int mid = min(left + size - 1, length - 1);
            int right = min(left + 2 * size - 1, length - 1);

            l = left;
            h = left + size - 1;
            mid = (l + h) / 2;
            Merge(arr, l, mid, h);
        }
    }

    if (size / 2 < length)
        Merge(arr, 0, size / 2 - 1, length - 1);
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
    RMergeSort(arr, 0, length - 1);
    // IterativeMergeSort2(arr, length);
    for (int i = 0; i < length; i++)
        cout << arr[i] << ", ";
    // for (int x : arr)
    //     cout << x << ", ";
    cout << endl;
    return 0;
}