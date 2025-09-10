
#include <algorithm>
#include <iostream>
#include <unordered_map>

#include "stack.h"

namespace bt
{

    template <class T>

    struct BtNode
    {
        BtNode<T> *lchild = nullptr;
        T value;
        BtNode<T> *rchild = nullptr;
    };

    template <class T>
    BtNode<T> *internalCreateFromTraversals(T preorder[], T inorder[], int startIdx, int endIdx, int &preorderIdx, unordered_map<T, int> &inorderMap, int length);

    template <class T>
    BtNode<T> *createFromTraversals(T preorder[], T inorder[], int length)
    {
        unordered_map<T, int> inorderMap;

        for (int i = 0; i < length; i++)
            inorderMap[inorder[i]] = i;

        int preorderIdx = 0;
        return internalCreateFromTraversals<T>(preorder, inorder, 0, length - 1, preorderIdx, inorderMap, length);
    }

    template <class T>
    BtNode<T> *internalCreateFromTraversals(T preorder[], T inorder[], int startIdx, int endIdx, int &preorderIdx, unordered_map<T, int> &inorderMap, int length)
    {
        if (startIdx > endIdx)
            return nullptr;

        BtNode<T> *node = new BtNode<T>();
        node->value = preorder[preorderIdx++];

        if (startIdx == endIdx)
            return node;

        int inorderIdx = inorderMap[node->value];

        node->lchild = internalCreateFromTraversals(preorder, inorder, startIdx, inorderIdx - 1, preorderIdx, inorderMap, length);
        node->rchild = internalCreateFromTraversals(preorder, inorder, inorderIdx + 1, endIdx, preorderIdx, inorderMap, length);

        return node;
    }

    template <class T>
    void rTraverseInOrder(BtNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        rTraverseInOrder(root->lchild, callback);
        callback(root->value);
        rTraverseInOrder(root->rchild, callback);
    }

    template <class T>
    void traverseInOrder(BtNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        stk::Stack<BtNode<T> *> *s = stk::createStack<BtNode<T> *>();

        BtNode<T> *node = root;

        while (node != nullptr || !stk::isEmpty(s))
        {
            if (node != nullptr)
            {
                stk::push(s, node);
                node = node->lchild;
            }
            else
            {
                node = stk::pop<BtNode<T> *>(s);
                callback(node->value);
                node = node->rchild;
            }
        }

        delete s;
    }

    template <class T>
    void rTraversePreOrder(BtNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        callback(root->value);
        rTraversePreOrder(root->lchild, callback);
        rTraversePreOrder(root->rchild, callback);
    }

    template <class T>
    void traversePreOrder(BtNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        stk::Stack<BtNode<T> *> *s = stk::createStack<BtNode<T> *>();

        BtNode<T> *node = root;

        while (node != nullptr || !stk::isEmpty(s))
        {
            if (node != nullptr)
            {
                callback(node->value);
                stk::push(s, node);
                node = node->lchild;
            }
            else
            {
                node = stk::pop<BtNode<T> *>(s);
                node = node->rchild;
            }
        }

        delete s;
    }

    template <class T>
    void traversePreOrder2(BtNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        stk::Stack<BtNode<T> *> *s = stk::createStack<BtNode<T> *>();

        stk::push(s, root);

        while (!stk::isEmpty(s))
        {
            BtNode<T> *node = stk::pop(s);
            callback(node->value);
            if (node->rchild) stk::push(s, node->rchild);
            if (node->lchild) stk::push(s, node->lchild);
        }

        delete s;
    }

    template <class T>
    void rTraversePostOrder(BtNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        rTraversePostOrder(root->lchild, callback);
        rTraversePostOrder(root->rchild, callback);
        callback(root->value);
    }

    template <class T>
    void traversePostOrder2(BtNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        stk::Stack<BtNode<T> *> *s1 = stk::createStack<BtNode<T> *>();
        stk::Stack<BtNode<T> *> *s2 = stk::createStack<BtNode<T> *>();

        stk::push(s1, root);

        while (!stk::isEmpty(s1))
        {
            BtNode<T> *node = stk::pop(s1);
            stk::push(s2, node);
            if (node->lchild) stk::push(s1, node->lchild);
            if (node->rchild) stk::push(s1, node->rchild);
        }

        delete s1;

        while (!stk::isEmpty(s2))
        {
            BtNode<T> *node = stk::pop<BtNode<T> *>(s2);
            callback(node->value);
        }

        delete s2;
    }

    template <class T>
    void traversePostOrder(BtNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        stk::Stack<BtNode<T> *> *s1 = stk::createStack<BtNode<T> *>();

        BtNode<T> *node = root;

        while (node != nullptr || !stk::isEmpty(s1))
        {
            if (node != nullptr)
            {
                stk::push(s1, node);
                node = node->lchild;
            }
            else
            {
                node = stk::pop(s1);
                long int address = (long int)node;
                if (address >= 0)
                {
                    stk::push(s1, (BtNode<T> *)-address);
                    node = node->rchild;
                }
                else
                {
                    BtNode<T> *temp = (BtNode<T> *)-address;
                    callback(temp->value);
                    node = nullptr;
                }
            }
        }

        delete s1;
    }

    template <class T>
    int rHeight(BtNode<T> *root)
    {
        if (root == nullptr)
            return -1;

        int lheight = rHeight(root->lchild);
        int rheight = rHeight(root->rchild);
        return std::max(lheight, rheight) + 1;
    }

    template <class T>
    int rCount(BtNode<T> *root)
    {
        if (root == nullptr)
            return 0;

        int lcount = rCount(root->lchild);
        int rcount = rCount(root->rchild);
        return lcount + rcount + 1;
    }

}  // namespace bt
