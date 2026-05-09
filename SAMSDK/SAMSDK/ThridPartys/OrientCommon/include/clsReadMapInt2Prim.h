#ifndef clsReadMapInt2Prim_h
#define clsReadMapInt2Prim_h

// Begin local includes
#include <clsReadCollectionBase.h>

// End local includes

template <class T>
class clsReadMapInt2Prim : public  clsReadCollectionBase
{
public:
	virtual ~clsReadMapInt2Prim();

	virtual int Size(void) = 0;
	virtual int Next(void) = 0;
	virtual T   Read(void) = 0;
	virtual int ReadKey(void) = 0;
};

#endif