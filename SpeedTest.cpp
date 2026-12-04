#include <cstdlib>
#include <ctime>
#include <iostream>
#include <iomanip>
#include <cassert>
#include "RedBlackTree.h"

using namespace std;


int main(){

	// create a simulated 3.7 million ID number system.
	const int N = 3700000;

	clock_t start = clock();
	RedBlackTree rbt = RedBlackTree();
	for(int i = 0; i < N; i++){
		rbt.Insert(i);
	}
	clock_t stop = clock();

	double duration = (static_cast<double>(stop - start)) / CLOCKS_PER_SEC;
	cout << "Collected " << rbt.Size() << " ID numbers in " << (duration) << " seconds." << endl;


	// use the same starter's clock() technique and time only each successful operation
	srand(static_cast<unsigned int>(time(nullptr)));
	cout << fixed << setprecision(9);
	int removed = 0;
	while (removed < 5) {
		int id = rand() % N;
		if (rbt.Contains(id)) {
			start = clock();
			rbt.Remove(id);
			stop = clock();
			duration = static_cast<double>(stop - start) / CLOCKS_PER_SEC;
			cout << "Remove(" << id << "): " << duration << " seconds." << endl;
			assert(!rbt.Contains(id));
			removed++;
		}
	}
	assert(rbt.Size() == N - 5);

	int inserted = 0;
	while (inserted < 5) {
		int id = rand() % (2 * N);
		if (!rbt.Contains(id)) {
			start = clock();
			rbt.Insert(id);
			stop = clock();
			duration = static_cast<double>(stop - start) / CLOCKS_PER_SEC;
			cout << "Insert(" << id << "): " << duration << " seconds." << endl;
			assert(rbt.Contains(id));
			inserted++;
		}
	}
	assert(rbt.Size() == N);
	cout << "Final size: " << rbt.Size() << endl;
	return 0;
}
