#include <iostream>

#include "bst.h"

using namespace std;

int main()
{
    int preorder[] = {30, 20, 10, 15, 25, 40, 50, 45};
    int length = sizeof(preorder) / sizeof(int);
    avl::BstNode<int> *root = avl::createFromPreOrderTraverse(preorder, length);
    cout << endl;
    avl::traversePreOrder<int>(root, [](int x)
                               { cout << x << ", "; });
    cout << endl;

    avl::traverseInOrder<int>(root, [](int x)
                              { cout << x << ", "; });
    cout << endl;
    return 0;
}