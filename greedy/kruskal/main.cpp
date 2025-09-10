#include <iostream>
#include "heap.h"
#include "dset.h"

using namespace std;

void InitializeHeap(Heap::HeapTree *tree)
{
    tree->Insert(Heap::HeapNode(1, 2, 28));
    tree->Insert(Heap::HeapNode(1, 6, 10));
    tree->Insert(Heap::HeapNode(2, 3, 16));
    tree->Insert(Heap::HeapNode(2, 7, 14));
    tree->Insert(Heap::HeapNode(3, 4, 12));
    tree->Insert(Heap::HeapNode(4, 5, 22));
    tree->Insert(Heap::HeapNode(4, 7, 18));
    tree->Insert(Heap::HeapNode(5, 6, 25));
    tree->Insert(Heap::HeapNode(5, 7, 24));
}

int main()
{
    int n = 7;

    Heap::HeapTree tree = Heap::HeapTree(n);
    InitializeHeap(&tree);

    dset::DSet dset(n);

    cout << endl;
    int cost = 0;
    int edgeCount = 0;
    while (!tree.IsEmpty() && edgeCount < n - 1)
    {
        Heap::HeapNode node = tree.Remove();
        if (dset.FindParent(node.u) != dset.FindParent(node.v))
        {
            dset.Union(node.v, node.u);
            cost += node.cost;
            edgeCount++;
            cout << "(" << node.u << ", " << node.v << ", " << node.cost << ")" << endl;
        }
    }
    cout << endl
         << "cost : " << cost << endl;

    return 0;
}