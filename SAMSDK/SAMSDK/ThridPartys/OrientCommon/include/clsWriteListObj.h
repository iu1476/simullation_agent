#ifndef clsWriteListObj_h
#define clsWriteListObj_h

// Begin local includes

#include <typTypeTag.h>
#include <clsWriteCollectionBase.h>

// End local includes

class clsUid;
class clsMementoWrite;

class clsWriteListObj : public  clsWriteCollectionBase
{
public:
	virtual ~clsWriteListObj();

	virtual clsMementoWrite* MakeWriteObj(typTypeTag cid, const clsUid& uid) = 0;
	virtual clsMementoWrite* MakeWriteObjWithPtr(typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(typTypeTag cid) = 0;
};

#endif
