#include <iostream>
#include <stdlib.h>
#include <stdio.h>

using namespace std;

template <class T>
struct Node
{
    T value;
    struct Node<T> *next;
};

template <class T>
struct LinkedList
{
    struct Node<T> *head = NULL;
    struct Node<T> *tail = NULL;
};

template <class T>
void Append(struct LinkedList<T> *list, T value)
{
    struct Node<T> *node = new struct Node<T>;

    node->next = NULL;
    node->value = value;

    if (list->head == NULL)
    {
        list->head = list->tail = node;
        return;
    }

    list->tail->next = node;
    list->tail = node;
}

template <class T>
void Insert(struct LinkedList<T> *list, int index, T value)
{
    Node<T> *newNode = new Node<T>{value, nullptr};

    Node<T> **ptr = &(list->head);

    int i = 0;
    // struct Node<T> *ptr = list->head;

    while (*ptr && i < index)
    {
        ptr = &((*ptr)->next);
        i++;
    }

    newNode->next = *ptr;
    *ptr = newNode;

    if (!newNode->next)
        list->tail = newNode;
}

template <class T>
void Remove(struct LinkedList<T> *list, int index)
{
    if (index == 0 || !list->head)
    {
        Node<T> *temp = list->head;
        list->head = list->head->next;
        delete temp;
        return;
    }

    int i = 0;
    struct Node<T> *ptr = list->head;

    while (ptr->next && i < index - 1)
    {
        ptr = ptr->next;
        i++;
    }

    if (ptr == list->tail)
        return;

    Node<T> *temp = ptr->next;
    ptr->next = ptr->next->next;
    delete temp;

    if (!ptr->next)
        list->tail = ptr;
}

template <class T>
void Reverse(LinkedList<T> *list)
{
    Node<T> *n, *p, *c, *tempHead;

    n = list->head;
    c = nullptr;
    p = nullptr;

    while (n != nullptr)
    {
        p = c;
        c = n;
        n = n->next;
        c->next = p;
    }

    tempHead = list->head;
    list->head = c;
    list->tail = tempHead;
}

template <class T>
Node<T> *ReverseNodes(Node<T> *current, Node<T> *prev)
{
    if (!current)
        return prev;

    Node<T> *res = ReverseNodes(current->next, current);

    current->next = prev;

    return res;
}

template <class T>
void ReverseLinkedList(LinkedList<T> *list)
{
    Node<T> *newHead = ReverseNodes<T>(list->head, nullptr);
    list->tail = list->head;
    list->head = newHead;
}

template <class T>
void Display(struct LinkedList<T> *list)
{
    struct Node<T> *ptr = list->head;
    while (ptr != NULL)
    {
        cout << ptr->value << ", ";
        ptr = ptr->next;
    }
}

int main()
{
    int nn = 10;
    int n2 = 12;
    int *p1 = &nn;
    int *p2 = &nn;

    cout << (p1 && p2) << endl
         << "---------------" << endl;
    struct LinkedList<int> *list = new struct LinkedList<int>;

    Append(list, 1);
    Append(list, 5);
    Append(list, 6);
    Append(list, 12);
    Append(list, 20);
    Append(list, 24);
    Display(list);
    cout << endl;
    // Reverse(list);
    ReverseLinkedList<int>(list);
    Display(list);
    // Remove(list, 0);
    // Display(list);
    cout << endl
         << "END" << endl;
    return 0;
}