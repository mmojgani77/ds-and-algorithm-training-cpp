// implement all methods of binary things Height, Search, Insert, Delete (with both InPre and InSucc), Count and first do it recursive and then try to do it iterative

#include <iostream>

#include "bst.h"
#include "queue.h"
// #include "stack.h"

using namespace std;

int main()
{
    int items[] = {50, 10, 40, 20, 30, 51, 41};
    int arrayLength = sizeof(items) / sizeof(int);

    avl::BstNode<int> *root = nullptr;

    root = avl::rInsert<int>(root, items[0]);

    for (int i = 1; i < arrayLength; i++)
        avl::rInsert<int>(root, items[i]);
    // bst::rInsert<int>(root, 20);
    // bst::rInsert<int>(root, 8);
    // bst::rInsert<int>(root, 30);

    cout << "height: " << avl::rHeight(root) << endl;
    cout << "count: " << avl::rCount(root) << endl;

    void (*callback)(int) = [](int val)
    {
        cout << val << ", ";
    };

    cout << "rInorder : ";
    avl::rTraverseInOrder<int>(root, callback);
    cout << endl
         << "inorder : ";
    avl::traverseInOrder<int>(root, callback);
    cout << endl
         << "--------------" << endl;

    // root = bst::rDelete(root, 50);
    // cout << "rInorder : ";
    // bst::rTraverseInOrder<int>(root, callback);
    // cout << endl;
    cout << "rPreorder : ";
    avl::rTraversePreOrder<int>(root, callback);
    cout << endl
         << "preOrder : ";
    avl::traversePreOrder<int>(root, callback);
    cout << endl
         << "--------------" << endl;

    cout << "rPostorder : ";
    avl::rTraversePostOrder<int>(root, callback);
    cout << endl
         << "postOrder: ";
    avl::traversePostOrder<int>(root, callback);
    cout << endl
         << "--------------" << endl;

    delete root;

    cout << endl
         << "end" << endl;

    return 0;
}