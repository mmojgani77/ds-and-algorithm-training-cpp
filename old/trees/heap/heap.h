
#include <algorithm>
#include <iostream>

#include "../../structures/queue.h"

namespace heap
{
    template <class T>
    class HeapTree
    {
       private:
        T* items = nullptr;
        int capacity;
        int elementsCount;

       public:
        HeapTree(int capacity)
        {
            this->capacity = capacity;
            this->elementsCount = 0;
            this->items = new T[capacity + 1];
            this->items[0] = 0;
        }

        HeapTree(T items[], int capacity) : HeapTree(capacity)
        {
            for (int i = 0; i < capacity; i++)
                this->Insert(items[i]);
        }

        ~HeapTree()
        {
            delete[] this->items;
        }

        void Insert(T item)
        {
            int i = this->elementsCount + 1;
            while (i > 1 && item > this->items[i / 2])
            {
                this->items[i] = this->items[i / 2];
                i /= 2;
            }
            this->items[i] = item;
            this->elementsCount++;
        }

        void Sort()
        {
            int elementsCount = this->elementsCount;
            while (!this->IsEmpty())
            {
                T item = this->Remove();
                this->items[this->elementsCount + 1] = item;
            }
            this->elementsCount = elementsCount;
        }

        T Remove()
        {
            T root = this->items[1];
            this->items[1] = this->items[this->elementsCount];
            this->items[this->elementsCount--] = 0;
            int i = 1;
            int j = 2 * i;

            while (j <= this->elementsCount)
            {
                if (this->items[j + 1] > this->items[j])
                {
                    j = j + 1;
                }

                if (this->items[j] > this->items[i])
                {
                    std::swap(this->items[j], this->items[i]);
                    i = j;
                    j = 2 * j;
                }
                else
                {
                    break;
                }
            }

            return root;
        }

        bool IsEmpty()
        {
            return this->elementsCount == 0;
        }
    };
}  // namespace heap