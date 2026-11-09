#include "RedBlackTree.h"
#include <stdexcept>

RedBlackTree::RedBlackTree(){
}

RedBlackTree::RedBlackTree(int value) {
    Insert(value);
}

RedBlackTree::RedBlackTree(const RedBlackTree& other) {
    root = CopyNodes(other.root, nullptr);
    numItems = other.numItems;
}

RBTNode* RedBlackTree::CopyNodes(
    const RBTNode* original, RBTNode* parent) {
    if (original == nullptr) {
        return nullptr;
    }
    RBTNode* copy = new RBTNode;
    copy->value = original->value;
    copy->color = original->color;
    copy->parent = parent; // use the copied parent instead of parent from original tree

    // to copy both left subtree and right subtree
    copy->left = CopyNodes(original->left, copy);
    copy->right = CopyNodes(original->right, copy);
    
    return copy;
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


// Reference: Video lecture 6_rbt_insert @ 12:05
// Used the 6-step insertion algorithm
void RedBlackTree::Insert(int value) {
    // Step 1: if tree is empty then insert a black root and stops
    if (root == nullptr) {
        root = new RBTNode;
        root->value = value;
        root->color = COLOR_BLACK;       // to make the root black
        numItems++;
        return;                          // insertion stops when the root is created
    }

    RBTNode* currNode = root;
    RBTNode* parentNode = nullptr;
    // to find where the new node belongs
    while (currNode != nullptr) {
        parentNode = currNode;     
        if (value < currNode->value) {
            currNode = currNode->left;
        } else if (value > currNode->value) {
            currNode = currNode->right;
        } else {
            throw invalid_argument("This value already exists in the tree.");
        }
    }

    // Step 2: if tree is not empty then insert a red leaf
    RBTNode* newNode = new RBTNode;  
    newNode->value = value;        
    newNode->color = COLOR_RED;     
    newNode->parent = parentNode;    // make the child point upward to its parent

    // make parent point downward to its child
    if (value < parentNode->value) {
        parentNode->left = newNode;
    } else {
        parentNode->right = newNode;
    }
    numItems++;

    // Step 3: if the parent is black, then stops
    // Reference: video lecture 6_rbt_insert @ 14:32
    if (parentNode->color == COLOR_BLACK) {
        return;
    }
    

    // Step 4: if the parent is red, then either do step 5 or step 6
    RBTNode* node = newNode;
    while (node != root && node->parent->color == COLOR_RED) {
        RBTNode* parentNode = node->parent;
        RBTNode* grandparent = parentNode->parent;
        RBTNode* uncle = nullptr;
        if (parentNode == grandparent->left) {
            uncle = grandparent->right;
        } else {
            uncle = grandparent->left;
        }

        // Step 6: if the uncle is red, then 
        // recolor and repeat the process again at the grandparent
        if (uncle != nullptr && uncle->color == COLOR_RED) {
            parentNode->color = COLOR_BLACK;
            uncle->color = COLOR_BLACK;
            grandparent->color = COLOR_RED;

            node = grandparent;   // to make the grandparent the node being checked next
        } else {
            // Step 5: if the uncle is black or missing, then rotate and recolor
            // Reference: Video lecture 6 provided and rotation cases and 
            // ChatGPT explained pointer updates 
            if (parentNode == grandparent->left) {
                if (node == parentNode->left) {
                    // case 1: LL uses right rotation and recolors
                    // Reference: video lecture 6_rbt_insert @ 15:44
                    RotateRight(grandparent);
                    parentNode->color = COLOR_BLACK;
                    grandparent->color = COLOR_RED;
                } else {
                    // case 2: LR uses 2 rotations and then recolors
                    // Reference: video lecture 6_rbt_insert @ 18:06
                    RotateLeft(parentNode);
                    RotateRight(grandparent);
                    node->color = COLOR_BLACK;
                    parentNode->color = COLOR_RED;
                    grandparent->color = COLOR_RED;
                }
            } else {
                if (node == parentNode->right) {
                    // case 3: RR rotates left and recolors
                    RotateLeft(grandparent);
                    parentNode->color = COLOR_BLACK;
                    grandparent->color = COLOR_RED;
                } else {
                    // case 4: RL right rotate, left rotate and recolors
                    RotateRight(parentNode);
                    RotateLeft(grandparent);
                    node->color = COLOR_BLACK;
                    parentNode->color = COLOR_RED;
                    grandparent->color = COLOR_RED;
                }
            }
            break;
        }
    }

    root->color = COLOR_BLACK;  // to ensure the property of RBT: root is always black
}

unsigned long long int RedBlackTree::Size() const {
    return numItems;
}


bool RedBlackTree::Contains(int value) const {
    RBTNode* currNode = root;        // create new pointer so root will not be change when searching
    while (currNode != nullptr){
        if (value == currNode->value){
            return true;
        } else if (value < currNode->value){
            currNode = currNode->left;
        } else {
            currNode = currNode->right;
        }
    }
    return false;
}


void RedBlackTree::RotateLeft(RBTNode* node) {
    RBTNode* rightChild = node->right; // the right child moves up to replace node
    node->right = rightChild->left;    // move its left subtree to the right of node

    // check for null since might be empty subtree
    if (rightChild->left != nullptr) {
        rightChild->left->parent = node;
    }

    rightChild->parent = node->parent; // put rightChild in node's previous position

    if (node->parent == nullptr) { // rotate at the root
        root = rightChild;   
    } else if (node == node->parent->left) { 
        node->parent->left = rightChild;  // connect the old parent's left edge
    } else {
        node->parent->right = rightChild; // connect the old parent's right edge
    }

    rightChild->left = node;
    node->parent = rightChild;
}


void RedBlackTree::RotateRight(RBTNode* node) {
    RBTNode* leftChild = node->left; // the left child moves up to replace node
    node->left = leftChild->right;    // move its right subtree to the left of node

    // check for null since might be empty subtree
    if (leftChild->right != nullptr) {
        leftChild->right->parent = node;
    }

    leftChild->parent = node->parent; // put leftChild in node's previous position

    if (node->parent == nullptr) { // rotate at the root
        root = leftChild;   
    } else if (node == node->parent->right) { 
        node->parent->right = leftChild;  // connect the old parent's right edge
    } else {
        node->parent->left = leftChild; // connect the old parent's left edge
    }

    leftChild->right = node;
    node->parent = leftChild;   // to update node's parent
}

// to return the minimum, which is the left most node
int RedBlackTree::GetMin() const {
    if (root == nullptr) {
        throw invalid_argument("There's no minimum because it's an empty tree.");
    }
    RBTNode* currNode = root;

    // moving left while a left child still exists
    while (currNode->left != nullptr) {
        currNode = currNode->left;
    }
    return currNode->value;
}


// to return the maximum, which is the right most node
int RedBlackTree::GetMax() const {
    if (root == nullptr) {
        throw invalid_argument("There's no minimum because it's an empty tree.");
    }
    RBTNode* currNode = root;

    // moving right while a right child still exists
    while (currNode->right != nullptr) {
        currNode = currNode->right;
    }
    return currNode->value;
}
