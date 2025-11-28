#include "parser.h"
#include "binary_tree.h"
#include "avl_tree.h"
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    ifstream file("tree.txt");
    if (!file.is_open()) {
        cout << "Error";
    }

    string tree;
    while (getline(file, tree)) {
        cout << "Input: " << tree << endl;

        BTNode* btroot = nullptr;
        try {
            btroot = parseTree(tree.c_str());

            cout << "Preorder:  ";
            preorder(btroot);
            cout << endl;

            cout << "Inorder:   ";
            inorder(btroot);
            cout << endl;

            cout << "Postorder: ";
            postorder(btroot);
            cout << endl;

        }
        catch (const invalid_argument& e) {
           cout << "Parsing failed: " << e.what()<<endl;
            return 1;
        }
        
        AVLNode* avlrot = nullptr;
        try {
            insertAllFromBT(btroot, avlrot);

            cout << (search(avlrot, 10) ? "Y" : "1N") << endl;
            cout << (search(avlrot, 99) ? "Y" : "2N") << endl;

            avlrot = remove(avlrot, 10);
            cout << (search(avlrot, 30) ? "Y" : "3N") << endl;

            cout << "Preorder" << endl;
            preorderIter(avlrot);
            cout << "\nInorder" << endl;
            inorderIter(avlrot);
            cout << "\nPostorder" << endl;
            postorderIter(avlrot);
            cout << "\nBFS" << endl;
            bfs(avlrot);
            cout << endl;
        }

        catch (const invalid_argument& e) {
            cout << "AVL failed: " << e.what() << endl;
            return 1;
        }
    
        destroyTree(avlrot);
        if (btroot) {
            destroyTree(btroot);
        }
    }
    file.close();
    return 0;
}