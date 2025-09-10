
#include <algorithm>
#include <iostream>

#include "stack.h"

namespace avl
{

    template <class T>

    struct BstNode
    {
        BstNode<T> *lchild = nullptr;
        T value;
        int height;
        BstNode<T> *rchild = nullptr;
    };

    template <class T>
    int calculateNodeHeight(struct BstNode<T> *node)
    {
        int hl = (node && node->lchild) ? node->lchild->height : 0;
        int hr = (node && node->rchild) ? node->rchild->height : 0;
        return std::max(hl, hr) + 1;
    }

    template <class T>
    int calculateBalanceFactor(struct BstNode<T> *node)
    {
        int hl = node && node->lchild ? node->lchild->height : 0;
        int hr = node && node->rchild ? node->rchild->height : 0;
        return hl - hr;
    }

    template <class T>
    BstNode<T> *applyLLRotation(BstNode<T> *p)
    {
        BstNode<T> *pl = p->lchild;
        BstNode<T> *plr = pl->rchild;

        pl->rchild = p;
        p->lchild = plr;
        p->height = calculateNodeHeight(p);
        pl->height = calculateNodeHeight(pl);

        return pl;
    }

    template <class T>
    BstNode<T> *applyLRRotation(BstNode<T> *p)
    {
        BstNode<T> *pl = p->lchild;
        BstNode<T> *plr = pl->rchild;

        p->lchild = plr->rchild;
        pl->rchild = plr->lchild;

        plr->lchild = pl;
        plr->rchild = p;

        pl->height = calculateNodeHeight(pl);
        p->height = calculateNodeHeight(p);
        plr->height = calculateNodeHeight(plr);

        return plr;
    }

    template <class T>
    BstNode<T> *applyRRRotation(BstNode<T> *p)
    {
        BstNode<T> *pr = p->rchild;
        BstNode<T> *prl = pr->lchild;

        p->rchild = prl;
        pr->lchild = p;

        p->height = calculateNodeHeight(p);
        pr->height = calculateNodeHeight(pr);

        return pr;
    }

    template <class T>
    BstNode<T> *applyRLRotation(BstNode<T> *p)
    {
        BstNode<T> *pr = p->rchild;
        BstNode<T> *prl = pr->lchild;

        p->rchild = prl->lchild;
        pr->lchild = prl->rchild;
        prl->lchild = p;
        prl->rchild = pr;

        pr->height = calculateNodeHeight(pr);
        p->height = calculateNodeHeight(p);
        prl->height = calculateNodeHeight(prl);

        return prl;
    }

    template <class T>
    BstNode<T> *applyRotationIfNeeded(BstNode<T> *node)
    {
        int bf = calculateBalanceFactor(node);
        int lbf = calculateBalanceFactor(node->lchild);
        int rbf = calculateBalanceFactor(node->rchild);

        if (bf == 2 && lbf == 1)
            return applyLLRotation(node);
        else if (bf == 2 && lbf == -1)
            return applyLRRotation(node);
        else if (bf == -2 && rbf == -1)
            return applyRRRotation(node);
        else if (bf == -2 && rbf == 1)
            return applyRLRotation(node);

        return node;
    }

    template <class T>
    BstNode<T> *rInsert(BstNode<T> *root, T value)
    {
        if (!root)
        {
            BstNode<T> *node = new BstNode<T>();
            node->value = value;
            node->lchild = nullptr;
            node->rchild = nullptr;
            node->height = 1;
            return node;
        }

        if (value < root->value)
            root->lchild = rInsert(root->lchild, value);
        else if (value > root->value)
            root->rchild = rInsert(root->rchild, value);

        root->height = calculateNodeHeight(root);

        return applyRotationIfNeeded(root);
    }

    template <class T>
    void rTraverseInOrder(BstNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        rTraverseInOrder(root->lchild, callback);
        callback(root->value);
        rTraverseInOrder(root->rchild, callback);
    }

    template <class T>
    void traverseInOrder(BstNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        stk::Stack<BstNode<T> *> *s = stk::createStack<BstNode<T> *>();

        BstNode<T> *node = root;

        while (node != nullptr || !stk::isEmpty(s))
        {
            if (node != nullptr)
            {
                stk::push(s, node);
                node = node->lchild;
            }
            else
            {
                node = stk::pop<BstNode<T> *>(s);
                callback(node->value);
                node = node->rchild;
            }
        }

        delete s;
    }

    template <class T>
    void rTraversePreOrder(BstNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        callback(root->value);
        rTraversePreOrder(root->lchild, callback);
        rTraversePreOrder(root->rchild, callback);
    }

    template <class T>
    void traversePreOrder(BstNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        stk::Stack<BstNode<T> *> *s = stk::createStack<BstNode<T> *>();

        BstNode<T> *node = root;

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
                node = stk::pop<BstNode<T> *>(s);
                node = node->rchild;
            }
        }

        delete s;
    }

    template <class T>
    void traversePreOrder2(BstNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        stk::Stack<BstNode<T> *> *s = stk::createStack<BstNode<T> *>();

        stk::push(s, root);

        while (!stk::isEmpty(s))
        {
            BstNode<T> *node = stk::pop(s);
            callback(node->value);
            if (node->rchild) stk::push(s, node->rchild);
            if (node->lchild) stk::push(s, node->lchild);
        }

        delete s;
    }

    template <class T>
    void rTraversePostOrder(BstNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        rTraversePostOrder(root->lchild, callback);
        rTraversePostOrder(root->rchild, callback);
        callback(root->value);
    }

    template <class T>
    void traversePostOrder2(BstNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        stk::Stack<BstNode<T> *> *s1 = stk::createStack<BstNode<T> *>();
        stk::Stack<BstNode<T> *> *s2 = stk::createStack<BstNode<T> *>();

        stk::push(s1, root);

        while (!stk::isEmpty(s1))
        {
            BstNode<T> *node = stk::pop(s1);
            stk::push(s2, node);
            if (node->lchild) stk::push(s1, node->lchild);
            if (node->rchild) stk::push(s1, node->rchild);
        }

        delete s1;

        while (!stk::isEmpty(s2))
        {
            BstNode<T> *node = stk::pop<BstNode<T> *>(s2);
            callback(node->value);
        }

        delete s2;
    }

    template <class T>
    void traversePostOrder(BstNode<T> *root, void (*callback)(T))
    {
        if (root == nullptr)
            return;

        stk::Stack<BstNode<T> *> *s1 = stk::createStack<BstNode<T> *>();

        BstNode<T> *node = root;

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
                    stk::push(s1, (BstNode<T> *)-address);
                    node = node->rchild;
                }
                else
                {
                    BstNode<T> *temp = (BstNode<T> *)-address;
                    callback(temp->value);
                    node = nullptr;
                }
            }
        }

        delete s1;
    }

    template <class T>
    int rHeight(BstNode<T> *root)
    {
        if (root == nullptr)
            return -1;

        int lheight = rHeight(root->lchild);
        int rheight = rHeight(root->rchild);
        return std::max(lheight, rheight) + 1;
    }

    template <class T>
    int rCount(BstNode<T> *root)
    {
        if (root == nullptr)
            return 0;

        int lcount = rCount(root->lchild);
        int rcount = rCount(root->rchild);
        return lcount + rcount + 1;
    }

    template <class T>
    BstNode<T> *rFindPredecessor(BstNode<T> *root)
    {
        if (!root) return nullptr;

        if (root->rchild == nullptr)
            return root;

        return rFindPredecessor(root->rchild);
    }

    template <class T>
    BstNode<T> *rFindSuccessor(BstNode<T> *root)
    {
        if (!root) return nullptr;

        if (root->lchild == nullptr)
            return root;

        return rFindSuccessor(root->lchild);
    }

    template <class T>
    BstNode<T> *rDelete(BstNode<T> *root, T item)
    {
        if (!root) return nullptr;

        if (item > root->value)
        {
            root->rchild = rDelete(root->rchild, item);
            root->height = calculateNodeHeight(root);
            return applyRotationIfNeeded(root);
        }

        if (item < root->value)
        {
            root->lchild = rDelete(root->lchild, item);
            root->height = calculateNodeHeight(root);
            return applyRotationIfNeeded(root);
        }

        if (root->lchild == nullptr && root->rchild == nullptr)
        {
            delete root;
            return nullptr;
        }

        if (root->lchild != nullptr ^ root->rchild != nullptr)
        {
            BstNode<T> *subtree = root->lchild ? root->lchild : root->rchild;
            delete root;
            // subtree->height = calculateNodeHeight(subtree);
            return subtree;
        }

        BstNode<T> *predecessorNode = rFindPredecessor(root->lchild);
        root->value = predecessorNode->value;
        root->lchild = rDelete(root->lchild, predecessorNode->value);
        root->height = calculateNodeHeight(root);

        // if (rHeight(root->lchild) > rHeight(root->rchild))
        // {
        //     BstNode<T> *predecessorNode = rFindPredecessor(root->lchild);
        //     root->value = predecessorNode->value;
        //     root->lchild = rDelete(root->lchild, predecessorNode->value);
        // }
        // else
        // {
        //     BstNode<T> *successorNode = rFindSuccessor(root->rchild);
        //     root->value = successorNode->value;
        //     root->rchild = rDelete(root->rchild, successorNode->value);
        // }
        return applyRotationIfNeeded(root);
    }

}  // namespace avl
