#ifndef clsReadMapInt2Obj_h
#define clsReadMapInt2Obj_h

// Begin local includes
#include <typTypeTag.h>
#include <clsIntCOW.h>
#include <clsReadCollectionBase.h>
// End local includes

class clsMementoRead;

class clsReadMapInt2Obj : public  clsReadCollectionBase
{
public:
	virtual ~clsReadMapInt2Obj();

	virtual int Next(void) = 0;
	virtual int ReadKey(void) = 0;

	virtual void* ReadObjPtr(typTypeTag cid) = 0;
	virtual const clsIntCOW* ReadObjCow(typTypeTag cid) = 0;
	virtual clsMementoRead* MakeReadObj(void) = 0;
};

#endif