#ifndef clsReadMapString2Prim_h
#define clsReadMapString2Prim_h

// Begin local includes

#include <QString>
#include <clsReadCollectionBase.h>

// End local includes

template <class T>
class clsReadMapString2Prim : public  clsReadCollectionBase
{
public:
	virtual ~clsReadMapString2Prim();

	virtual int Size(void) = 0;
	virtual int Next(void) = 0;
	virtual T   Read(void) = 0;
	virtual QString ReadKey(void) = 0;
};

#endif