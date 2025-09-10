#include <iostream>
#include <algorithm>

using namespace std;

// void InsertionSort(int arr[], int length)
// {
//     for (int i = 1; i < length; i++)
//     {
//         // int j = i - 1;
//         // int item = arr[i];
//         // while (j >= 0 && arr[j] > item)
//         // {
//         //     arr[j + 1] = arr[j];
//         //     j--;
//         // }
//         // arr[j + 1] = item;

//         int j, item = arr[i];
//         for (j = i - 1; j >= 0 && arr[j] > item; j--)
//         {
//             arr[j + 1] = arr[j];
//         }
//         arr[j + 1] = item;
//     }
// }

void InsertionSort(int arr[], int length)
{
    for (int i = 1; i < length; i++)
    {
        int j, item = arr[i];

        for (j = i; j > 0 && arr[j - 1] > item; j--)
            arr[j] = arr[j - 1];

        arr[j] = item;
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