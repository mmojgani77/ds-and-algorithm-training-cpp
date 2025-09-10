#include <iostream>
#include <algorithm>

using namespace std;

int Partition(int arr[], int l, int h)
{
    int pivot = arr[l];
    int i = l + 1;
    int j = h;
    while (true)
    {
        while (i <= j && arr[i] <= pivot)
            i++;

        while (i <= j && arr[j] > pivot)
            j--;

        if (i > j)
            break;

        swap(arr[i], arr[j]);
        i++;
        j--;
    }
    swap(arr[l], arr[j]);
    return j;
}
void QuickSort(int arr[], int start, int end)
{
    if (start >= end)
        return;

    int partitionIdx = Partition(arr, start, end);
    QuickSort(arr, partitionIdx + 1, end);
    QuickSort(arr, start, partitionIdx - 1);
}
int main()
{
    int arr[] = {9, 12, 3, 1, 13, 72, 92, 4, 99, 5, 3};
    // int arr[] = {7, 6, 5, 4, 3, 2, 1};
    // int arr[] = {1, 2, 3, 4, 5, 6, 7, 8};
    // int arr[] = {20, 10, 30};
    // int arr[] = {4, 3, 2, 4};

    int length = sizeof(arr) / sizeof(int);
    QuickSort(arr, 0, length - 1);
    for (int x : arr)
        cout << x << ", ";
    cout << endl;
    return 0;
}