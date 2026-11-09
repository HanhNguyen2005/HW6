all: rbt-tests rbt-first

rbt-tests: RedBlackTree.cpp RedBlackTree.h RedBlackTreeTests.cpp
	g++ -Wall -O3 -g -std=c++17 RedBlackTree.cpp RedBlackTreeTests.cpp -o rbt-tests

rbt-first: RedBlackTree.cpp RedBlackTree.h RedBlackTreeTestsFirstStep.cpp
	g++ -Wall -O3 -g -std=c++17 RedBlackTree.cpp RedBlackTreeTestsFirstStep.cpp -o rbt-first

clean:
	rm -f rbt-tests rbt-first