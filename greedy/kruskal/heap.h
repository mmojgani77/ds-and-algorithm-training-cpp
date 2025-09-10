#include <iostream>
#include <algorithm>

using namespace std;

namespace Heap
{
    class HeapNode
    {
    public:
        int u;
        int v;
        int cost;

    public:
        HeapNode(int u, int v, int cost)
        {
            this->u = u;
            this->v = v;
            this->cost = cost;
        }
    };

    class HeapTree
    {
    private:
        int capacity;
        int count;
        HeapNode **heap;

    public:
        HeapTree(int capacity)
        {
            this->capacity = capacity;
            this->heap = new HeapNode *[capacity + 1];
            this->heap[0] = 0;
            this->count = 0;
        }

        bool IsEmpty()
        {
            return this->count <= 0;
        }

        void Insert(HeapNode node)
        {
            int idx = this->count + 1;
            this->heap[idx] = new HeapNode(node);
            while (idx > 1 && this->heap[idx]->cost < this->heap[idx / 2]->cost)
                swap(this->heap[idx], this->heap[idx / 2]);
            this->count++;
        }

        HeapNode Remove()
        {
            if (IsEmpty())
                throw runtime_error("Empty heap");

            HeapNode node = *this->heap[1];
            delete this->heap[1];
            this->heap[1] = this->heap[this->count--];
            int p = 1;
            int childIdx = p * 2;
            while (childIdx <= this->count)
            {
                int rchild = childIdx + 1;
                if (rchild <= this->count && this->heap[rchild]->cost < this->heap[childIdx]->cost)
                    childIdx = rchild;

                if (this->heap[childIdx]->cost < this->heap[p]->cost)
                {
                    swap(this->heap[childIdx], this->heap[p]);
                    p = childIdx;
                    childIdx = 2 * p;
                    continue;
                }
                break;
            }

            return node;
        }
    };

}