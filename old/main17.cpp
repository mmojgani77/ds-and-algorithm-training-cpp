#include <iostream>
#include <algorithm>

#include "./trees/heap/heap.h"

using namespace std;

int main()
{
    int items[] = {10, 20, 30, 15, 5, 40, 35};
    int length = sizeof(items) / sizeof(int);

    heap::HeapTree<int> *heap = new heap::HeapTree<int>(length);

    for (int item : items)
    {
        heap->Insert(item);
    }
    cout << endl;

    heap->Sort();

    while (!heap->IsEmpty())
    {
        cout << heap->Remove() << ", ";
    }

    cout << endl;

    return 0;
}