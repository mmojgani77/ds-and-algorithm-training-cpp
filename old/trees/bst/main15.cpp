#include <iostream>

#include "bt.h"

using namespace std;

int main()
{
    int preorder[] = {4, 7, 9, 6, 3, 2, 5, 8, 1};
    int inorder[] = {7, 6, 9, 3, 4, 5, 8, 2, 1};
    int length = sizeof(preorder) / sizeof(int);
    bt::BtNode<int> *root = bt::createFromTraversals<int>(preorder, inorder, length);
    cout << endl;
    bt::traversePreOrder<int>(root, [](int x)
                              { cout << x << ", "; });
    cout << endl;

    bt::traverseInOrder<int>(root, [](int x)
                             { cout << x << ", "; });
    cout << endl;
    return 0;
}