#include "RedBlackTree.h"
#include <stdexcept>

RedBlackTree::RedBlackTree(){
}

string RedBlackTree::ToPrefixString(RBTNode* n) const {
    if (n == nullptr) {
        return "";
    }

    string color;

    // to check the current node's color and choose letter R/B
    if (n->color == COLOR_RED) {
    color = "R";
    } else {
        color = "B";
    }

    return " " + color + to_string(n->value) + " " + ToPrefixString(n->left) 
    + ToPrefixString(n->right);    // follow the order: print left right
}


string RedBlackTree::ToInfixString(RBTNode* n) const {
    if (n == nullptr) {
        return "";
    }

    string color;

    // to check the current node's color and choose letter R/B
    if (n->color == COLOR_RED) {
    color = "R";
    } else {
        color = "B";
    }

    return ToInfixString(n->left) + " " + color + to_string(n->value) 
    + " " + ToInfixString(n->right);    // follow the order: left print right
}


string RedBlackTree::ToPostfixString(RBTNode* n) const {
    if (n == nullptr) {
        return "";
    }

    string color;

    // to check the current node's color and choose letter R/B
    if (n->color == COLOR_RED) {
    color = "R";
    } else {
        color = "B";
    }

    return ToPostfixString(n->left) + ToPostfixString(n->right)
        + " " + color + to_string(n->value) + " ";    // follow the order: left right print
}


void RedBlackTree::Insert(int value) {
    if (root == nullptr) {
        root = new RBTNode;
        root->value = value;
        root->color = COLOR_BLACK;       // to make the root black
        numItems++;
    } else if (value == root->value){    // to throw exception when there's duplicate value
        throw invalid_argument("This value is already present in the tree!");
    }
}

unsigned long long int RedBlackTree::Size() const {
    return numItems;
}