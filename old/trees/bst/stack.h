#include <iostream>

using namespace std;

namespace stk
{
    template <class T>
    struct StackNode
    {
        T value;
        StackNode<T> *next = nullptr;
    };

    template <class T>
    struct Stack
    {
        int length = 0;
        struct StackNode<T> *top = nullptr;
    };

    template <class T>
    Stack<T> *createStack()
    {
        Stack<T> *s = new Stack<T>();
        s->top = nullptr;
        return s;
    }

    template <class T>
    bool isEmpty(Stack<T> *s)
    {
        return s->top == nullptr;
    }

    template <class T>
    void push(Stack<T> *s, T item)
    {
        StackNode<T> *node = new StackNode<T>();

        node->value = item;
        node->next = s->top;
        s->top = node;

        s->length++;
    }

    template <class T>
    T pop(Stack<T> *s)
    {
        if (isEmpty(s))
            throw runtime_error("Stack is empty");

        StackNode<T> *node = s->top;
        s->top = s->top->next;
        s->length--;
        T value = node->value;
        delete node;
        return value;
    }

    template <class T>
    T top(Stack<T> *s)
    {
        if (isEmpty(s))
            throw runtime_error("Stack is empty");

        return s->top->value;
    }

    template <class T>
    int getLength(Stack<T> *s)
    {
        return s->length;
    }
}  // namespace stk