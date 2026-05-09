#ifndef clsWriteMapInt2Obj_h
#define clsWriteMapInt2Obj_h


// Begin local includes

#include <typTypeTag.h>
#include <clsWriteCollectionBase.h>

// End local includes

class clsUid;
class clsMementoWrite;

class clsWriteMapInt2Obj : public  clsWriteCollectionBase
{
public:
	virtual ~clsWriteMapInt2Obj();

	virtual clsMementoWrite* MakeWriteObj(const int& key, typTypeTag cid, const clsUid& uid) = 0;
	virtual clsMementoWrite* MakeWriteObjWithPtr(const int& key, typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(const int& key, typTypeTag cid) = 0;
};

#endif