#ifndef clsReadListObj_h
#define clsReadListObj_h

// Begin local includes
#include <typTypeTag.h>
#include <clsIntCOW.h>
#include <clsReadCollectionBase.h>
// End local includes

class clsMementoRead;

class clsReadListObj : public  clsReadCollectionBase
{
public:
	virtual ~clsReadListObj();

	virtual int Size(void) = 0;
	virtual int Columns(void) = 0;
	virtual int Next(void) = 0;

	virtual void* ReadObjPtr(typTypeTag cid) = 0;
	virtual const clsIntCOW* ReadObjCow(typTypeTag cid) = 0;
	virtual clsMementoRead* MakeReadObj(void) = 0;
};

#endif
