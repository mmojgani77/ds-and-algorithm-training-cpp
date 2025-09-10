#include <iostream>
#include <algorithm>

using namespace std;

void SelectionSort(int arr[], int length)
{
    for (int i = 0; i < length - 1; i++)
    {
        int minIndex = i;
        int j;

        for (j = i + 1; j < length; j++)
        {
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }

        swap(arr[minIndex], arr[i]);
    }
}
int main()
{
    int arr[] = {9, 12, 3, 1, 13, 72, 92, 4, 99, 5, 3};
    int length = sizeof(arr) / sizeof(int);
    SelectionSort(arr, length);
    for (int x : arr)
        cout << x << ", ";
    cout << endl;
    return 0;
}