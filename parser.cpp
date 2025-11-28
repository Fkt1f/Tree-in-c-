#include "parser.h"
#include "binary_tree.h"
#include <cctype>
#include <stdexcept>
using namespace std;

const char* skipSpaces(const char* s) {
    while (*s && isspace(*s)) ++s;
    return s;
}

BTNode* parseNode(const char*& s);
BTNode* parseSubtree(const char*& s);

BTNode* parseOptionalSubtree(const char*& s) {
    s = skipSpaces(s);
    if (*s != '(') {
        throw invalid_argument("Expected '(' for subtree");
    }
    ++s;
    s = skipSpaces(s);
    if (*s == ')') {
        ++s;
        return nullptr;
    }
    return parseSubtree(s);
}

BTNode* parseSubtree(const char*& s) {
    
    BTNode* node = parseNode(s);
    BTNode* left = nullptr;
    BTNode* right = nullptr;

    s = skipSpaces(s);
    if (*s == '(') {
        left = parseOptionalSubtree(s);
    }

    s = skipSpaces(s);
    if (*s == '(') {
        right = parseOptionalSubtree(s);
    }

    s = skipSpaces(s);
    if (*s != ')') {
        throw invalid_argument("Missing closing ')' or too many children");
    }
    ++s;

    node->left = left;
    node->right = right;
    return node;
}

BTNode* parseNode(const char*& s) {
    s = skipSpaces(s);
    if (!isdigit(*s) && *s != '-') {
        throw invalid_argument("Expected integer value");
    }

    bool neg = false;
    if (*s == '-') {
        neg = true;
        ++s;
        if (!isdigit(*s)) {
            throw invalid_argument("Invalid negative number");
        }
    }

    int val = 0;
    while (isdigit(*s)) {
        val = val * 10 + (*s - '0');
        ++s;
    }
    if (neg) val = -val;

    return createNode(val);
}

BTNode* parseTree(const char* str) {
    if (!str) {
        throw invalid_argument("Input string is null");
    }

    const char* s = str;
    s = skipSpaces(s);
    if (*s != '(') {
        throw invalid_argument("Tree must start with '('");
    }

    BTNode* root;
    s = skipSpaces(s + 1);
    if (*s == ')') {
        throw invalid_argument("Empty tree not allowed");
    }

    s = str;
    ++s;
    root = parseSubtree(s);

    s = skipSpaces(s);
    if (*s != '\0') {
        throw invalid_argument("Unexpected characters after tree");
    }

    return root;
}