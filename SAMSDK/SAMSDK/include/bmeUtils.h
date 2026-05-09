/* -*- mode: c++ -*- */
#ifndef bmeUtils_h
#define bmeUtils_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <qglobal.h>
//
// SECTION: Forward declarations
//

//
// SECTION: Static Data
//

//////////////////////
// Temporary data storage

int* bmeFaceNodeList();
int* bmeEdgeNodeList();

/////////////////////////
/// Heap Sort Algorithm to rearrange an array in increasing order 

void bmeHeapSort(
	const uint numNodes,
	const int* nod,
	int* nod_table
);


////////////////////////
/// Binary search algorithm to find the index of a particular value in the array

int bmeBinarySearch(
	const int* nod,
	const int* nod_table,
	const uint numNodes,
	int externalnodenum,
	int jlo
);

//
//
//

class bmeUtils
{
public:
	////////////////////////
	/// Algorithm to return the next prime number larger than the specified value.

	static uint NextPrime(uint search);
};

#endif  // #ifdef bmeUtils_h