#ifndef clsReadListPrim_h
#define clsReadListPrim_h

// Begin local includes
#include <clsReadCollectionBase.h>

// End local includes

template <class T>
class clsReadListPrim : public  clsReadCollectionBase
{
public:
	virtual ~clsReadListPrim();

	virtual int Size(void) = 0;
	virtual int Columns(void) = 0;
	virtual int Next(void) = 0;
	virtual T   Read(void) = 0;
	virtual int Read(T* data, int size) = 0;
};

#endif