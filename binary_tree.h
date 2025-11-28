#ifndef BINARY_TREE_H
#define BINARY_TREE_H

struct BTNode {
    int data;
    BTNode* left;
    BTNode* right;
    BTNode(int val);
};

BTNode* createNode(int val);

void preorder(BTNode* root);
void inorder(BTNode* root);
void postorder(BTNode* root);

void destroyTree(BTNode* root);

#endif