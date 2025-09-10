#include <iostream>

#include "avl.h"

using namespace std;

int main()
{
    // int items[] = {50, 10, 40, 20, 30, 51, 41};
    int items[] = {40, 30, 20, 10};
    int length = sizeof(items) / sizeof(int);

    avl::BstNode<int> *root = nullptr;

    root = avl::rInsert<int>(root, items[0]);

    for (int i = 1; i < length; i++)
        root = avl::rInsert<int>(root, items[i]);

    cout << endl;
    root = avl::rDelete(root, 40);
    avl::traversePreOrder<int>(root, [](int x)
                               { cout << x << ", "; });
    cout << endl;

    avl::traverseInOrder<int>(root, [](int x)
                              { cout << x << ", "; });
    cout << endl;
    return 0;
}