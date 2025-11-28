#include "binary_tree.h"
#include <iostream>
using namespace std;

BTNode::BTNode(int val) {
    data = val;
    left = nullptr;
    right = nullptr;
}

BTNode* createNode(int val) {
    return new BTNode(val);
}

void preorder(BTNode* root) {
    if (!root){
        return;
}
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(BTNode* root) {
    if (!root) { 
        return; 
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void postorder(BTNode* root) {
    if (!root) { 
        return; 
    }
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

void destroyTree(BTNode* root) {
    if (!root) { 
        return; 
    }
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}