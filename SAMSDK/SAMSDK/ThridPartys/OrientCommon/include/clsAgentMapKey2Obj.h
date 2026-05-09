#ifndef clsAgentMapKey2Obj_h
#define clsAgentMapKey2Obj_h

// Begin local includes
#include <typTypeTag.h>
#include <clsIntCOW.h>

// End local includes

class clsUid;
class clsWriteVisitor;
class clsMementoWrite;
class clsPC;

template <class K> class clsAgentMapKey2Obj
{
public:
	virtual ~clsAgentMapKey2Obj();

	virtual bool Snap(void) = 0;
	virtual void Flush(void) = 0;

	virtual void First() = 0;
	virtual void Next() = 0;
	virtual bool IsDone() const = 0;
	virtual const K& Key() const = 0;

	virtual const clsIntCOW* Get(const K& key, typTypeTag baseCid) = 0;

	virtual bool DoWrite(const K& key) const = 0;
	virtual bool Present(const K& key) const = 0;
	virtual void SetDirty(const K& key) = 0;

	virtual clsMementoWrite* MakeWriteObj(const K& key, typTypeTag cid, const clsUid& uid) = 0;
	virtual clsMementoWrite* MakeWriteObjWithPtr(const K& key, typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void Remove(const K& key) = 0;

	virtual void RefCountInc(void) = 0;
	virtual void RefCountDec(void) = 0;
	virtual int  GetRefCount(void) const = 0;

	virtual void Release(void) const = 0;

	virtual bool ReadOnly(void) const = 0;

	virtual void RegisterPC(clsPC* pc) const = 0;

private:
};

#endif