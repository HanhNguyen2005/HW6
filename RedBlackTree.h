#ifndef REDBLACKTREE_H
#define REDBLACKTREE_H

#define COLOR_RED 0
#define COLOR_BLACK 1
#define COLOR_DOUBLE_BLACK 2

#include <string>
using namespace std;

// Reference: video lecture 6_rbt_insert @ 25:20
struct RBTNode {
    unsigned short int color = COLOR_RED;
    int value;
    RBTNode* left = nullptr;  // pointer to left child
    RBTNode* right = nullptr; // pointer to right child
    RBTNode* parent = nullptr;
    // Reference: video lecture part 2 (remove) @ 6:35
    bool IsNullNode = false;
};


class RedBlackTree {
public:
    RedBlackTree(int value);
    RedBlackTree();
    RedBlackTree(const RedBlackTree& other);
    ~RedBlackTree();

    void Insert(int value);
    void Remove(int value);
    bool Contains(int value) const;
    int GetMin() const;
    int GetMax() const;
    unsigned long long int Size() const;

    string ToInfixString() const {
        return ToInfixString(root);
    }
    string ToPrefixString() const {
        return ToPrefixString(root);
    }
    string ToPostfixString() const {
        return ToPostfixString(root);
    }

private:
    unsigned long long int numItems = 0;
    RBTNode* root = nullptr;
    RBTNode* CopyNodes(const RBTNode* original, RBTNode* parent);

    string ToInfixString(RBTNode* n) const;
    string ToPrefixString(RBTNode* n) const;
    string ToPostfixString(RBTNode* n) const;

    void RotateLeft(RBTNode* node);
    void RotateRight(RBTNode* node);
    RBTNode* DoReplacement(RBTNode* node);
    void RemoveHelper(unsigned short int deletedColor, RBTNode* replacement);
    void FixDoubleBlack(RBTNode* node);
};

#endif
