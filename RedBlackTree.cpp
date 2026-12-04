#include "RedBlackTree.h"
#include <stdexcept>

RedBlackTree::RedBlackTree(){
}

// Reference: video lecture part 2 (remove) @ 0:30
// remove the remaining nodes so allocated memory is freed
RedBlackTree::~RedBlackTree() {
    while (root != nullptr) {
        Remove(root->value);
    }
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
    // insertion time: around 0.000002 seconds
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


// Reference: in-class pseudocode for the search, replacement and repair
// Reference: video lecture part 2 (remove) @ 0:53
void RedBlackTree::Remove(int value) {
    // removal time: around 0.000006 seconds
    RBTNode* node = root;
    // search for the node to be deleted
    while (node != nullptr && node->value != value) {
        if (value < node->value) {
            node = node->left;
        } else {
            node = node->right;
        }
    }
    if (node == nullptr) {
        throw invalid_argument("This value is not in the tree.");
    }

    // save the color before DoReplacement deletes the node, so not
    // read deleted memory when following the D/R color rules
    unsigned short int deletedColor = node->color;
    RBTNode* replacement = DoReplacement(node);
    if (replacement == nullptr) {
        return; // the two-child case completed
    }

    RemoveHelper(deletedColor, replacement);

    // the temporary null node is not in final tree
    if (replacement->IsNullNode) {
        RBTNode* parentNode = replacement->parent;
        if (parentNode == nullptr) {
            root = nullptr;
        } else if (parentNode->left == replacement) {
            parentNode->left = nullptr;
        } else {
            parentNode->right = nullptr;
        }
        delete replacement;
    }
}

// Reference: in-class pseudocode for DoReplacement and its three child cases
// Reference: video lecture part 2 (remove) @ 1:15, 5:46
RBTNode* RedBlackTree::DoReplacement(RBTNode* node) {
    if (node->left != nullptr && node->right != nullptr) {
        // two children: go right once and then keep left to find the in-order successor
        // Reference: video lecture part 2 (remove) @ 18:07
        RBTNode* successor = node->right;
        while (successor->left != nullptr) {
            successor = successor->left;
        }
        int successorValue = successor->value;
        Remove(successorValue); // includes all repairs before copying the value
        node->value = successorValue;
        return nullptr; 
    }

    RBTNode* replacement;
    if (node->left == nullptr && node->right == nullptr) {
        // zero children: create a black null node to keep the position of replacement
        replacement = new RBTNode;
        replacement->value = 0; 
        replacement->color = COLOR_BLACK;
        replacement->IsNullNode = true;
    } else {
        // one child: promote that child with its subtree
        replacement = node->left != nullptr ? node->left : node->right;
    }

    // put the replacement where the deleted node was
    replacement->parent = node->parent;
    if (node->parent == nullptr) {
        root = replacement;
    } else if (node == node->parent->left) {
        node->parent->left = replacement;
    } else {
        node->parent->right = replacement;
    }
    delete node;
    numItems--; 
    return replacement;
}

// Reference: in-class pseudocode for RemoveHelper and the four D/R color rules
// Reference: video lecture part 2 (remove) @ 8:07
void RedBlackTree::RemoveHelper(unsigned short int deletedColor, RBTNode* replacement) {
    // Step 1: if R is the root, then mark it black and stop
    if (replacement == root) {
        replacement->color = COLOR_BLACK;
        return;
    }
    // Step 2: if D was red, then mark R black and stop
    if (deletedColor == COLOR_RED) {
        replacement->color = COLOR_BLACK;
        return;
    }
    // Step 3: if R is red then mark it black and stop
    if (replacement->color == COLOR_RED) {
        replacement->color = COLOR_BLACK;
        return;
    }
    // Step 4: D and R are black so mark R double black and repair it
    replacement->color = COLOR_DOUBLE_BLACK;
    FixDoubleBlack(replacement);
}

// Reference: video lecture part 2 (remove) @ 9:04
void RedBlackTree::FixDoubleBlack(RBTNode* node) {
    // Step 1: the extra black can disappear at the root
    if (node == root) {
        node->color = COLOR_BLACK;
        return;
    }

    RBTNode* parentNode = node->parent;
    bool onLeft = (node == parentNode->left);
    RBTNode* sibling = onLeft ? parentNode->right : parentNode->left;

    if (sibling == nullptr) {
        throw logic_error("Double-black node has no sibling.");
    }

    // Step 3: red sibling -> recolor and rotate parent and check the same node again
    // Reference: video lecture part 2 (remove) @ 16:10
    if (sibling->color == COLOR_RED) {
        parentNode->color = COLOR_RED;
        sibling->color = COLOR_BLACK;
        if (onLeft) RotateLeft(parentNode);
        else RotateRight(parentNode);
        FixDoubleBlack(node);
        return;
    }

    // Step 2: black sibling -> examine its children (nephews)
    bool leftRed = sibling->left != nullptr && sibling->left->color == COLOR_RED;
    bool rightRed = sibling->right != nullptr && sibling->right->color == COLOR_RED;

    // Reference: video lecture part 2 (remove) @ 9:39
    if (!leftRed && !rightRed) {
        sibling->color = COLOR_RED;
        node->color = COLOR_BLACK;
        if (parentNode->color == COLOR_RED) {
            parentNode->color = COLOR_BLACK; 
        } else {
            parentNode->color = COLOR_DOUBLE_BLACK;
            FixDoubleBlack(parentNode); // repeat upward
        }
        return;
    }

    // Reference: video lecture part 2 (remove) @ 11:49
    // save the parent's color because the promoted node must inherit it
    unsigned short int parentColor = parentNode->color;
    if (!onLeft) { // sibling is on the left
        if (leftRed) {
            // LL rotate right at the parent
            RBTNode* nephew = sibling->left;
            RotateRight(parentNode);
            nephew->color = COLOR_BLACK;
            sibling->color = parentColor;
        } else {
            // LR rotate left at the sibling then right at the parent
            RBTNode* nephew = sibling->right;
            RotateLeft(sibling);
            RotateRight(parentNode);
            nephew->color = parentColor;
        }
    } else { // sibling is on the right
        if (rightRed) {
            // RR rotate left at the parent
            // Reference: video lecture part 2 (remove) @ 12:55
            RBTNode* nephew = sibling->right;
            RotateLeft(parentNode);
            nephew->color = COLOR_BLACK;
            sibling->color = parentColor;
        } else {
            // RL: rotate right at the sibling then left at the parent
            // Reference: video lecture part 2 (remove) @ 14:25
            RBTNode* nephew = sibling->left;
            RotateRight(sibling);
            RotateLeft(parentNode);
            nephew->color = parentColor;
        }
    }
    parentNode->color = COLOR_BLACK;
    node->color = COLOR_BLACK; // rotation and recoloring discard the extra black
}
