#ifndef clsxp2DArrayInt_h
#define clsxp2DArrayInt_h

// Begin local includes

#include <cow2DArrayInt.h>


class clsxp2DArrayInt : public cow2DArrayInt
{
public:
	inline clsxp2DArrayInt(int r, int c) : cow2DArrayInt(r, c) {};

	clsxp2DArrayInt& operator=(const cow2DArrayInt& rhs);
};

clsxp2DArrayInt clsxp2DArrayIntFromCow(const cow2DArrayInt& cow);

#endif
