#ifndef clsReadMapString2Obj_h
#define clsReadMapString2Obj_h

// Begin local includes
#include <typTypeTag.h>
#include <QString>
#include <clsIntCOW.h>
#include <clsReadCollectionBase.h>
// End local includes

class clsMementoRead;

class clsReadMapString2Obj : public  clsReadCollectionBase
{
public:
	virtual ~clsReadMapString2Obj();

	virtual int Next(void) = 0;
	virtual QString ReadKey(void) = 0;

	virtual const clsIntCOW* ReadObjCow(typTypeTag cid) = 0;
	virtual clsMementoRead* MakeReadObj(void) = 0;
};

#endif