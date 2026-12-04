#include <stdexcept>

#include <iostream>
#include <cassert>
#include <random>
#include "RedBlackTree.h"

using namespace std;

void TestSimpleConstructor(){
	cout << "Testing Simple Constructor... " << endl;
	RedBlackTree rbt = RedBlackTree();
	//cout << "empty r-b-tree: " << rbt.ToInfixString() << endl;
	assert(rbt.ToInfixString() == "");
	
	cout << "PASSED!"<< endl << endl;
}

void TestConstructor(){
	cout << "Testing Constructor W/Int Input..." << endl;
	RedBlackTree rbt = RedBlackTree(15);
	assert(rbt.ToPrefixString() == " B15 ");

	cout << "PASSED!"<< endl << endl;
}

void TestInsertFirstNode(){
	cout << "Testing Insert One Node..." << endl;
	RedBlackTree rbt = RedBlackTree();
	rbt.Insert(30);
	//cout << "rbt: " << rbt.ToPrefixString() << endl;
	assert(rbt.ToPrefixString() == " B30 ");

	cout << "PASSED!" << endl << endl;
}


void TestInsertSecondNode(){
	cout << "Testing Insert Second Node..." << endl;
	RedBlackTree *rbt = new RedBlackTree();
	rbt->Insert(30);
	rbt->Insert(15);
	assert(rbt->ToPrefixString() == " B30  R15 ");
	delete rbt;
	
	rbt = new RedBlackTree();
	rbt->Insert(30);
	rbt->Insert(45);
	assert(rbt->ToPrefixString() == " B30  R45 ");	
	delete rbt;

	cout << "PASSED!" << endl << endl;
}


void TestInsertThirdNode(){
	cout << "Testing Insert Third Node..." << endl;
	RedBlackTree *rbt = new RedBlackTree();
	rbt->Insert(30);
	rbt->Insert(15);
	rbt->Insert(10); // Left Left
	//cout << "rbt: "  << rbt->ToPrefixString() << endl;
	assert(rbt->ToPrefixString() == " B15  R10  R30 ");
	delete rbt;
	
	rbt = new RedBlackTree(); 
	rbt->Insert(30);
	rbt->Insert(15);
	rbt->Insert(25); // Right Left
	assert(rbt->ToPrefixString() == " B25  R15  R30 ");
	delete rbt;
	
	rbt = new RedBlackTree();
	rbt->Insert(30);
	rbt->Insert(15);
	rbt->Insert(45); // Easy case
	assert(rbt->ToPrefixString() == " B30  R15  R45 ");
	delete rbt;
	
	rbt = new RedBlackTree();
	rbt->Insert(10);
	rbt->Insert(20);
	rbt->Insert(30); // Right Right
	assert(rbt->ToPrefixString() == " B20  R10  R30 ");
	delete rbt;

	
	rbt = new RedBlackTree();
	rbt->Insert(10);
	rbt->Insert(30);
	rbt->Insert(20); // Right Left
	assert(rbt->ToPrefixString() == " B20  R10  R30 ");
	delete rbt;
	cout << "PASSED!" << endl << endl;
}

void TestInsertFourthNode(){
	cout << "Testing Insert Fourth Node..." << endl;
	RedBlackTree left;
    left.Insert(30);
    left.Insert(15);
    left.Insert(45);
    left.Insert(10);
    assert(left.ToPrefixString() == " B30  B15  R10  B45 ");
    assert(left.Size() == 4);

    RedBlackTree right;
    right.Insert(30);
    right.Insert(15);
    right.Insert(45);
    right.Insert(50);
    assert(right.ToPrefixString() == " B30  B15  B45  R50 ");
    assert(right.Size() == 4);
	
	cout << "PASSED!" << endl << endl;
}

void TestInsertFifthNode(){
	cout << "Testing Insert Fifth Node..." << endl;
	RedBlackTree *rbt = new RedBlackTree();
	rbt->Insert(30);
	rbt->Insert(15);
	rbt->Insert(45);
	rbt->Insert(10);
	rbt->Insert(25);
	//cout << "result: "  << rbt->ToPrefixString() << endl;
	assert(rbt->ToPrefixString() == " B30  B15  R10  R25  B45 ");
	delete rbt;
	
	RedBlackTree increase;
	for (int value = 10; value <= 50; value += 10) {
		increase.Insert(value);
	}
	assert(increase.ToPrefixString()
		== " B20  B10  B40  R30  R50 ");
	assert(increase.Size() == 5);
	
	cout << "PASSED!" << endl << endl;
}


void TestToStrings(){
	cout << "Testing ToString Methods..." << endl;

	RedBlackTree rbt = RedBlackTree();
	rbt.Insert(12);
	rbt.Insert(11);
	rbt.Insert(15);
	rbt.Insert(5);
	rbt.Insert(13);
	rbt.Insert(7);

	assert(rbt.ToPrefixString() == " B12  B7  R5  R11  B15  R13 ");
	assert(rbt.ToInfixString() == " R5  B7  R11  B12  R13  B15 ");
	assert(rbt.ToPostfixString() == " R5  R11  B7  R13  B15  B12 ");

	cout << "PASSED!" << endl << endl;
}

void TestInsertRandomTests(){
	cout << "Testing Random Insert Stuff..." << endl;
	cout << "\t This test passes if it doesn't crash and valgrind reports no issues" << endl;
	RedBlackTree *rbt = new RedBlackTree();
	rbt->Insert(15);
	rbt->Insert(13);
	rbt->Insert(20);
	rbt->Insert(12);
	cout << endl;
	//cout << "tree: " << rbt->ToInfixString() << endl;
	delete rbt;
	
	
	// probably should have a delete or something here
	rbt = new RedBlackTree();
	//cout << endl << "NEW TREE" << endl;
	rbt->Insert(12);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	rbt->Insert(11);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	rbt->Insert(15);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	rbt->Insert(5);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	rbt->Insert(13);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	rbt->Insert(7);
	//cout << "tree: "  << rbt->ToInfixString() << endl;
	delete rbt;
	
	
	rbt = new RedBlackTree();
	//cout << endl << "NEW TREE" << endl;
	rbt->Insert(12);
	//cout << "tree: "  << rbt->ToPrefixString() << endl;
	rbt->Insert(10);
	//cout << "tree: "  << rbt->ToPrefixString() << endl;
	rbt->Insert(8);
	//cout << "tree: "  << rbt->ToPrefixString() << endl;
	delete rbt;
	
	cout << "PASSED!" << endl << endl;
}

void TestCopyConstructor(){
	cout << "Testing Copy Constructor..." << endl;

	RedBlackTree rbt1 = RedBlackTree();
	rbt1.Insert(11);
	rbt1.Insert(23);
	rbt1.Insert(9);
	rbt1.Insert(52);
	rbt1.Insert(31);
	rbt1.Insert(4);

	assert(rbt1.ToPrefixString() == " B11  B9  R4  B31  R23  R52 ");

	RedBlackTree rbt2 = RedBlackTree(rbt1);

	assert(rbt2.ToPrefixString() == rbt1.ToPrefixString());

	rbt1.Insert(200);
	assert(rbt2.ToPrefixString() != rbt1.ToPrefixString());

	cout << "PASSED!" << endl << endl;
}






void TestContains(){
	cout << "Testing Contains..." << endl;

	RedBlackTree *rbt = new RedBlackTree();
	assert(rbt->Contains(6) == false);
	delete rbt;

	rbt = new RedBlackTree();
	rbt->Insert(40);
	rbt->Insert(22);
	rbt->Insert(15);
	rbt->Insert(31);
	rbt->Insert(55);
	rbt->Insert(12);
	rbt->Insert(17);
	rbt->Insert(29);
	rbt->Insert(34);
	
	assert(rbt->Contains(34));
	assert(rbt->Contains(40)); 
	assert(rbt->Contains(12)); 
	assert(rbt->Contains(55)); 
	assert(!rbt->Contains(10)); 
	assert(!rbt->Contains(30)); 
	assert(!rbt->Contains(60)); 
	assert(rbt->Size() == 9);
	delete rbt;
	cout << "PASSED!" << endl << endl;
}




void TestGetMinimumMaximum(){
	cout << "Testing Get Minimum and Get Maximum..." << endl;
	RedBlackTree tree;
    tree.Insert(30);
    assert(tree.GetMin() == 30);
    assert(tree.GetMax() == 30);

    tree.Insert(15);
    tree.Insert(45);
    tree.Insert(-10);
    tree.Insert(60);
    assert(tree.GetMin() == -10);
    assert(tree.GetMax() == 60);
    assert(tree.Size() == 5);

	cout << "PASSED!" << endl << endl;
}

void TestRemoveRedLeaf() {
    cout << "Testing removal of red leaves..." << endl;
    RedBlackTree tree;
    tree.Insert(50);
    tree.Insert(22);
    tree.Insert(73);

    tree.Remove(22);
    assert(tree.ToPrefixString() == " B50  R73 ");
    assert(tree.Size() == 2);
    assert(!tree.Contains(22));

    tree.Remove(73);
    assert(tree.ToPrefixString() == " B50 ");
    assert(tree.Size() == 1);
    assert(!tree.Contains(73));

    tree.Remove(50);
    assert(tree.ToPrefixString() == "");
    assert(tree.Size() == 0);

    cout << "PASSED!" << endl;
}

void TestRemoveOneChild() {
    cout << "Testing Remove One Child..." << endl;

    RedBlackTree left;
    left.Insert(50);
    left.Insert(22);
    left.Remove(50);
    assert(left.ToPrefixString() == " B22 ");
    assert(left.Size() == 1);

    RedBlackTree right;
    right.Insert(50);
    right.Insert(73);
    right.Remove(50);
    assert(right.ToPrefixString() == " B73 ");
    assert(right.Size() == 1);

    RedBlackTree internal;
    internal.Insert(50);
    internal.Insert(22);
    internal.Insert(73);
    internal.Insert(10);
    internal.Remove(22);
    assert(internal.ToPrefixString() == " B50  B10  B73 ");
    assert(internal.Size() == 3);

    cout << "PASSED!" << endl << endl;
}

void TestRemoveTwoChildren() {
    cout << "Testing Remove Two Children..." << endl;

    // the successor is the immediate right child
    RedBlackTree immediate;
    immediate.Insert(50);
    immediate.Insert(22);
    immediate.Insert(73);
    immediate.Remove(50);
    assert(immediate.ToPrefixString() == " B73  R22 ");
    assert(!immediate.Contains(50));
    assert(immediate.Size() == 2);

	// the successor has one child that must replace it
    RedBlackTree child;
    child.Insert(50);
    child.Insert(22);
    child.Insert(73);
    child.Insert(80);
    child.Remove(50);
    assert(child.ToPrefixString() == " B73  B22  B80 ");
    assert(child.Size() == 3);

    // the successor is far down the right subtree
    RedBlackTree deeper;
    deeper.Insert(50);
    deeper.Insert(22);
    deeper.Insert(73);
    deeper.Insert(60);
    deeper.Remove(50);
    assert(deeper.ToPrefixString() == " B60  B22  B73 ");
    assert(deeper.Size() == 3);

    cout << "PASSED!" << endl << endl;
}

void TestRemoveDoubleBlack() {
    cout << "Testing Remove Double Black..." << endl;

    // LL
    RedBlackTree ll;
    ll.Insert(40);
    ll.Insert(20);
    ll.Insert(50);
    ll.Insert(10);
    ll.Remove(50);
    assert(ll.ToPrefixString() == " B20  B10  B40 ");
    assert(ll.Size() == 3);

    // LR
    RedBlackTree lr;
    lr.Insert(40);
    lr.Insert(10);
    lr.Insert(50);
    lr.Insert(20);
    lr.Remove(50);
    assert(lr.ToPrefixString() == " B20  B10  B40 ");
    assert(lr.Size() == 3);

    // RR
    RedBlackTree rr;
    rr.Insert(20);
    rr.Insert(10);
    rr.Insert(30);
    rr.Insert(40);
    rr.Remove(10);
    assert(rr.ToPrefixString() == " B30  B20  B40 ");
    assert(rr.Size() == 3);

    // RL
    RedBlackTree rl;
    rl.Insert(20);
    rl.Insert(10);
    rl.Insert(40);
    rl.Insert(30);
    rl.Remove(10);
    assert(rl.ToPrefixString() == " B30  B20  B40 ");
    assert(rl.Size() == 3);

    cout << "PASSED!" << endl << endl;
}

void TestRemoveRecoloring() {
    cout << "Testing Remove Recoloring..." << endl;

    // black sibling with black children
    RedBlackTree upward;
    upward.Insert(20);
    upward.Insert(10);
    upward.Insert(30);
    upward.Insert(5);
    upward.Remove(5);
    upward.Remove(10);
    assert(upward.ToPrefixString() == " B20  R30 ");
    assert(upward.Size() == 2);
    upward.Remove(20);
    upward.Remove(30);
    assert(upward.Size() == 0);
    assert(upward.ToPrefixString() == "");

    // red sibling: rotate and repair 
    RedBlackTree redSibling;
    redSibling.Insert(1);
    redSibling.Insert(2);
    redSibling.Insert(3);
    redSibling.Insert(4);
    redSibling.Insert(5);
    redSibling.Insert(6);
    redSibling.Remove(1);
    assert(redSibling.ToPrefixString() == " B4  B2  R3  B5  R6 ");
    assert(redSibling.Size() == 5);

    cout << "PASSED!" << endl << endl;
}

void TestRemoveMissingValue() {
    cout << "Testing Remove Missing Value..." << endl;
    RedBlackTree tree;
    bool exceptionThrown = false;
    try {
        tree.Remove(50);
    } catch (const invalid_argument&) {
        exceptionThrown = true;
    }
    assert(exceptionThrown);
    assert(tree.Size() == 0);

    tree.Insert(50);
    exceptionThrown = false;
    try {
        tree.Remove(99);
    } catch (const invalid_argument&) {
        exceptionThrown = true;
    }
    assert(exceptionThrown);
    assert(tree.ToPrefixString() == " B50 ");
    assert(tree.Size() == 1);

    cout << "PASSED!" << endl << endl;
}

int main(){
	TestSimpleConstructor();
	TestConstructor();
	
	TestInsertFirstNode();
	TestInsertSecondNode();
	TestInsertThirdNode();
	TestInsertFourthNode();
	TestInsertFifthNode();

	TestToStrings();
	TestInsertRandomTests();

	TestCopyConstructor();

	TestContains();
	TestGetMinimumMaximum();

	TestRemoveRedLeaf();
    TestRemoveOneChild();
    TestRemoveTwoChildren();
    TestRemoveDoubleBlack();
    TestRemoveRecoloring();
    TestRemoveMissingValue();
	
	cout << "ALL TESTS PASSED!!" << endl;
	return 0;
}
