#include <iostream>
#include <algorithm>

using namespace std;

void InsertionSort(int arr[], int length)
{
    for (int i = 0; i < length - 1; i++)
    {
        for (int j = 0; j < length - 1 - i; j++)
        {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}
int main()
{
    int arr[] = {9, 12, 3, 1, 13, 72, 92, 4, 99, 5, 3};
    int length = sizeof(arr) / sizeof(int);
    InsertionSort(arr, length);
    for (int x : arr)
        cout << x << ", ";
    cout << endl;
    return 0;
}