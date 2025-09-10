#include <iostream>

using namespace std;

namespace qu
{
    template <class T>
    struct QNode
    {
        T value;
        QNode<T> *next = nullptr;
    };

    template <class T>
    struct Queue
    {
        int length = 0;
        struct QNode<T> *frontPtr = nullptr;
        struct QNode<T> *rearPtr = nullptr;
    };

    template <class T>
    Queue<T> *createQueue()
    {
        Queue<T> *q = new Queue<T>();
        q->frontPtr = q->rearPtr = nullptr;
        return q;
    }

    template <class T>
    bool isEmpty(Queue<T> *q)
    {
        return q->frontPtr == nullptr;
    }

    template <class T>
    void enqueue(Queue<T> *q, T item)
    {
        QNode<T> *node = new QNode<T>();

        node->value = item;
        node->next = nullptr;

        if (q->frontPtr == nullptr)
        {
            q->frontPtr = q->rearPtr = node;
            q->length++;
            return;
        }

        q->rearPtr->next = node;
        q->rearPtr = node;
        q->length++;
    }

    template <class T>
    T dequeue(Queue<T> *q)
    {
        if (isEmpty(q))
            throw runtime_error("Queue is empty");

        QNode<T> *node = q->frontPtr;
        q->frontPtr = q->frontPtr->next;
        q->length--;
        T value = node->value;
        delete node;
        return value;
    }

    template <class T>
    int getLength(Queue<T> *p)
    {
        return p->length;
    }
}