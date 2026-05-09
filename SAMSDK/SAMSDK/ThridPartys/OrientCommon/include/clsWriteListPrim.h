#ifndef clsWriteListPrim_h
#define clsWriteListPrim_h

// Begin local includes

#include <clsWriteCollectionBase.h>
// End local includes

template <class T>
class clsWriteListPrim : public  clsWriteCollectionBase
{
public:
	virtual ~clsWriteListPrim();
	virtual void Write(const T& data) = 0;
	virtual void Write(const T* data, int size = 1) = 0;
};

#endif