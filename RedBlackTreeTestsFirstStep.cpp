
#include <iostream>
#include <cassert>
#include <random>
#include "RedBlackTree.h"

/**
 * 
 * This "First Step" tests file is useful to get your project started
 * 
 * To run this code you only need to implement
 * 	+ The Constructor
 * 	+ The Insert() function to insert only one node
 * 	+ The ToInfixString() function to print a tree containing only one node
 * 
**/

using namespace std;

void TestSimpleConstructor(){
	cout << "Testing Simple Constructor... " << endl;
	RedBlackTree rbt = RedBlackTree();
	//cout << "empty r-b-tree: " << rbt.ToInfixString() << endl;
	assert(rbt.ToInfixString() == "");
	
	cout << "PASSED!"<< endl << endl;
}


void TestCopyConstructor() {
    cout << "Testing copy constructor..." << endl;
    // copy an empty tree
    RedBlackTree empty;
    RedBlackTree emptyCopy(empty);
    assert(emptyCopy.Size() == 0);
    assert(emptyCopy.ToPrefixString() == "");

    // copy a tree with nodes
    RedBlackTree original;
    original.Insert(50);
    original.Insert(22);
    original.Insert(73);

    RedBlackTree copied(original);
    assert(copied.ToPrefixString() == original.ToPrefixString());
    assert(copied.Size() == 3);

    // test if any changes to the copy when changing the original
    original.Insert(12);
    assert(!copied.Contains(12));
    assert(copied.ToPrefixString() == " B50  R22  R73 ");
    assert(copied.Size() == 3);

    // test if any changes to the original when changing the copy
    copied.Insert(94);
    assert(copied.Contains(94));
    assert(!original.Contains(94));

    cout << "PASSED!" << endl;
}

void TestInsertFirstNode(){
	cout << "Testing Insert One Node..." << endl;
	RedBlackTree rbt = RedBlackTree();
	rbt.Insert(30);
	//cout << "rbt: " << rbt.ToPrefixString() << endl;
	assert(rbt.ToInfixString() == " B30 ");

	cout << "PASSED!" << endl << endl;
}


void TestSize(){
	cout << "Testing Size..." << endl;
	RedBlackTree rbt = RedBlackTree();
	assert(rbt.Size() == 0);
	cout << "PASSED!" << endl << endl;

}

void TestContains(){
	cout << "Testing Contains..." << endl;
	RedBlackTree rbt = RedBlackTree();
	assert(!rbt.Contains(16));

	rbt.Insert(10);
	assert(rbt.Contains(10));
	cout << "PASSED!" << endl << endl;

}

void TestInsertWithoutRotation(){
	cout << "Testing insertion without rotation..." << endl;

    // Step 1
    RedBlackTree first;
    first.Insert(50);
    assert(first.ToPrefixString() == " B50 ");
    assert(first.Size() == 1);

    // Step 2 & 3
    RedBlackTree left;
    left.Insert(50);
    left.Insert(22);
    assert(left.ToPrefixString() == " B50  R22 ");
    assert(left.Size() == 2);
    assert(left.Contains(22));

    // Step 2 & 3
    RedBlackTree right;
    right.Insert(50);
    right.Insert(73);
    assert(right.ToPrefixString() == " B50  R73 ");
    assert(right.Size() == 2);
    assert(right.Contains(73));

    // 3rd node goes on either side -> stop
    RedBlackTree both;
    both.Insert(50);
    both.Insert(22);
    both.Insert(73);
    assert(both.ToPrefixString() == " B50  R22  R73 ");
    assert(both.Size() == 3);

    // not allowing duplicates
    bool exceptionThrown = false;
    try {
        both.Insert(22);
    } catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }
    assert(exceptionThrown);
    assert(both.Size() == 3);
    assert(both.ToPrefixString() == " B50  R22  R73 ");
    cout << "PASSED!" << endl;
}

void TestInsertWithRotation() {
    cout << "Testing insertion with rotation..." << endl;
    int sequences[4][3] = {
        {30, 20, 10}, // LL
        {30, 10, 20}, // LR
        {10, 20, 30}, // RR
        {10, 30, 20}  // RL
    };

    for (int i = 0; i < 4; i++) {
        RedBlackTree tree;
        for (int j = 0; j < 3; j++) {
            tree.Insert(sequences[i][j]);
        }
        assert(tree.ToPrefixString() == " B20  R10  R30 ");
        assert(tree.Size() == 3);
    }

    // red uncle case:
    RedBlackTree recolor;
    recolor.Insert(20);
    recolor.Insert(10);
    recolor.Insert(30);
    recolor.Insert(5);
    assert(recolor.ToPrefixString() == " B20  B10  R5  B30 ");
    assert(recolor.Size() == 4);

    // repair continues
    RedBlackTree upward;
    for (int value = 1; value <= 8; value++) {
        upward.Insert(value);
    }

    assert(upward.ToPrefixString()
           == " B4  R2  B1  B3  R6  B5  B7  R8 ");
    assert(upward.Size() == 8);

    cout << "PASSED!" << endl;
}

void TestIntegerConstructor() {
    cout << "Testing integer constructor..." << endl;
    RedBlackTree tree(50);
    assert(tree.ToPrefixString() == " B50 ");
    assert(tree.Size() == 1);
    assert(tree.Contains(50));
    assert(tree.GetMin() == 50);
    assert(tree.GetMax() == 50);

    tree.Insert(22);
    assert(tree.ToPrefixString() == " B50  R22 ");
    assert(tree.Size() == 2);

    cout << "PASSED!" << endl;
}

void TestMinMax() {
    cout << "Testing GetMin and GetMax..." << endl;
    RedBlackTree tree;

    // test with an empty tree -> throw an exception
    bool minThrew = false;
    bool maxThrew = false;
    try {
        tree.GetMin();
    } catch (const std::invalid_argument&) {
        minThrew = true;
    }

    try {
        tree.GetMax();
    } catch (const std::invalid_argument&) {
        maxThrew = true;
    }
    assert(minThrew);
    assert(maxThrew);

    // test with one node
    tree.Insert(20);
    assert(tree.GetMin() == 20);
    assert(tree.GetMax() == 20);

    // check levels and negative values
    tree.Insert(10);
    tree.Insert(40);
    tree.Insert(30);
    tree.Insert(-5);
    tree.Insert(60);
    assert(tree.GetMin() == -5);
    assert(tree.GetMax() == 60);

    // check if there are any changes to the tree
    string before = tree.ToPrefixString();
    assert(tree.GetMin() == -5);
    assert(tree.GetMax() == 60);
    assert(tree.ToPrefixString() == before);
    assert(tree.Size() == 6);

    cout << "PASSED!" << endl;
}

int main(){	
	TestSimpleConstructor();
    TestIntegerConstructor();
    TestCopyConstructor();
	TestInsertFirstNode();
	TestSize();
	TestContains();
	TestInsertWithoutRotation();
    TestInsertWithRotation();
    TestMinMax();

	cout << "ALL TESTS PASSED!!" << endl;
	return 0;
}
