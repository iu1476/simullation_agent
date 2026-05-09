#ifndef clsAgentListObj_h
#define clsAgentListObj_h

// Begin local includes
#include <typTypeTag.h>
#include <clsIntCOW.h>

// End local includes

class clsUid;
class clsWriteVisitor;
class clsMementoWrite;
class clsPC;

class clsAgentListObj
{
public:
	virtual ~clsAgentListObj();

	virtual int Size(void) = 0;

	virtual const clsIntCOW* Get(int index, typTypeTag baseCid) = 0;

	virtual int Snap(void) = 0;
	virtual void Flush(void) = 0;

	virtual int DoWrite(int index) = 0;
	virtual void SetDirty(int index) = 0;

	virtual clsMementoWrite* MakeWriteObj(int index, typTypeTag cid, const clsUid& uid) = 0;
	virtual clsMementoWrite* MakeWriteObjWithPtr(int index, typTypeTag cid, const clsUid& uid, const void* objPtr);

	virtual void RefCountInc(void) = 0;
	virtual void RefCountDec(void) = 0;
	virtual int  GetRefCount(void) const = 0;

	virtual void Release(void) const = 0;

	virtual int ReadOnly(void) const = 0;

	virtual void RegisterPC(clsPC* pc) const = 0;

private:
};

#endif