#ifndef AVL_TREE_H
#define AVL_TREE_H

struct BTNode;

struct AVLNode {
    int data;
    int height;
    AVLNode* left;
    AVLNode* right;
    AVLNode(int val);
};

int getHeight(AVLNode* node);
int getBalance(AVLNode* node);
AVLNode* rotateRight(AVLNode* y);
AVLNode* rotateLeft(AVLNode* x);

AVLNode* balanceNode(AVLNode* node);
AVLNode* insert(AVLNode* node, int val);
AVLNode* remove(AVLNode* node, int val);
bool search(AVLNode* node, int val);

void destroyTree(AVLNode* node);

void preorderIter(AVLNode* root);
void inorderIter(AVLNode* root);
void postorderIter(AVLNode* root);

void bfs(AVLNode* root);

void insertAllFromBT(BTNode* btRoot, AVLNode*& avlRoot);

#endif