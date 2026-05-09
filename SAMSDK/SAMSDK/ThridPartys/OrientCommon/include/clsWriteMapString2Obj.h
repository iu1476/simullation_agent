#ifndef clsWriteMapString2Obj_h
#define clsWriteMapString2Obj_h

// Begin local includes

#include <typTypeTag.h>
#include <clsWriteCollectionBase.h>

// End local includes

class QString;
class clsUid;
class clsMementoWrite;

class clsWriteMapString2Obj : public  clsWriteCollectionBase
{
public:
	virtual ~clsWriteMapString2Obj();

	virtual clsMementoWrite* MakeWriteObj(const QString& key, typTypeTag cid, const clsUid& uid) = 0;
	virtual clsMementoWrite* MakeWriteObjWithPtr(const QString& key, typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(const QString& key, typTypeTag cid) = 0;
};

#endif