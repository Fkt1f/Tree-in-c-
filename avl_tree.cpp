#include "avl_tree.h"
#include "queue.h"
#include <iostream>
#include "ptr_stack.h"
#include "binary_tree.h"
#include <cstring>
using namespace std;


AVLNode::AVLNode(int val) {
    data = val;
    height = 1;
    left = nullptr;
    right = nullptr;
}

int getHeight(AVLNode* node) {
    if (!node) {
        return 0;
    }
    return node->height;
}

int getBalance(AVLNode* node) {
    if (!node) {
        throw "node empty";
    }
    return getHeight(node->left) - getHeight(node->right);
}

AVLNode* rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVLNode* rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

void destroyTree(AVLNode* node) {
    if (node) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

AVLNode* balanceNode(AVLNode* node) {
    if (!node) {
        return node;
    }

    node->height = max(getHeight(node->left), getHeight(node->right)) + 1;

    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0)
        return rotateRight(node);

    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && getBalance(node->right) <= 0)
        return rotateLeft(node);

    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

bool search(AVLNode* node, int val) {
    while (node) {
        if (val == node->data) {
            return true;
        }
        if (val < node->data)
            node = node->left;
        else
            node = node->right;
    }
    return false;
}

AVLNode* insert(AVLNode* node, int val) {
    if (!node) {
        return new AVLNode(val);
    }
    if (val < node->data) {
        node->left = insert(node->left, val);
    }
    else if (val > node->data) {
        node->right = insert(node->right, val);
    }
    else{
        return node;
    }

    return balanceNode(node);
}

AVLNode* minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current && current->left)
        current = current->left;
    return current;
}

AVLNode* remove(AVLNode* node, int val) {
    if (!node) {
        return node;
    }
    if (val < node->data) {
        node->left = remove(node->left, val);
    }
    else if (val > node->data){
        node->right = remove(node->right, val);
}
    else {
        if (!node->left || !node->right) {
            AVLNode* temp = node->left ? node->left : node->right;
            if (!temp) {
                temp = node;
                node = nullptr;
            }
            else {
                *node = *temp;
                delete temp;
            }
        }
        else {
            AVLNode* temp = minValueNode(node->right);
            node->data = temp->data;
            node->right = remove(node->right, temp->data);
        }
    }

    if (!node) {
        return node;
    }
    return balanceNode(node);
}

void preorderIter(AVLNode* root) {
    if (!root) {
        return;
    }
    PtrStack st;
    initPtrStack(&st);
    pushPtr(&st, root);
    while (!isPtrStackEmpty(&st)) {
        AVLNode* cur = (AVLNode*)popPtr(&st);
        cout << cur->data << " ";
        if (cur->right) {
            pushPtr(&st, cur->right);
        }
        if (cur->left) {
            pushPtr(&st, cur->left);
        }
    }
    destroyPtrStack(&st);
}

void inorderIter(AVLNode* root) {
    if (!root) {
        return;
    }
    PtrStack st;
    initPtrStack(&st);
    AVLNode* cur = root;
    while (cur || !isPtrStackEmpty(&st)) {
        while (cur) {
            pushPtr(&st, cur);
            cur = cur->left;
        }
        cur = (AVLNode*)popPtr(&st);
        cout << cur->data << " ";
        cur = cur->right;
    }
    destroyPtrStack(&st);
}

void postorderIter(AVLNode* root) {
    if (!root) {
        return;
    }
    PtrStack st1, st2;
    initPtrStack(&st1);
    initPtrStack(&st2);
    pushPtr(&st1, root);
    while (!isPtrStackEmpty(&st1)) {
        AVLNode* cur = (AVLNode*)popPtr(&st1);
        pushPtr(&st2, cur);
        if (cur->left) pushPtr(&st1, cur->left);
        if (cur->right) pushPtr(&st1, cur->right);
    }
    while (!isPtrStackEmpty(&st2)) {
        AVLNode* node = (AVLNode*)popPtr(&st2);
        cout << node->data << " ";
    }
    destroyPtrStack(&st2);
    destroyPtrStack(&st1);
}

void bfs(AVLNode* root) {
    if (!root) { 
        return;
    }
    Queue q;
    q.push(root);
    while (!q.empty()) {
        AVLNode* cur = q.pop();
        cout << cur->data << " ";
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
}

void insertAllFromBT(BTNode* btRoot, AVLNode*& avlRoot) {
    if (!btRoot) return;
    avlRoot = insert(avlRoot, btRoot->data);
    insertAllFromBT(btRoot->left, avlRoot);
    insertAllFromBT(btRoot->right, avlRoot);
}