#ifndef romAgentMapKey2Obj_h
#define romAgentMapKey2Obj_h

// Begin local includes
#include <typTypeTag.h>
#include <omiBtree.h>
#include <clsAgentMapKey2Obj.h>
#include <rfmTable.h>
// End local includes

class clsUid;
class clsMementoWrite;
class romTransporter;

struct romAgentMapKey2ObjStat
{
	romAgentMapKey2ObjStat(int d, int o, bool p) : m_Dirty(d), m_Ordinal(o), m_Present(p) {};
	int m_Dirty;
	int m_Ordinal;
	bool m_Present;
};

template <class K>
class romAgentMapKey2Obj : public clsAgentMapKey2Obj<K>
{
public:
	romAgentMapKey2Obj(romTransporter& transporter, int oid);
	romAgentMapKey2Obj(romTransporter& transporter, int oid, const rfmHandle& handle);

	inline rfmHandle Handle(void) { return m_Table.Handle(); };
	inline void Clear(void) { m_Table.Truncate(0); }

	virtual ~romAgentMapKey2Obj();

	virtual bool Snap(void);
	virtual void Flush(void);

	virtual void First();
	virtual void Next();
	virtual bool IsDone() const;
	virtual const K& Key() const;

	virtual const clsIntCOW* Get(const K& key, typTypeTag baseCid);

	virtual bool DoWrite(const K& key) const;
	virtual bool Present(const K& key) const;
	virtual void SetDirty(const K& key);

	virtual clsMementoWrite* MakeWriteObj(const K& key, typTypeTag cid, const clsUid& uid);
	virtual clsMementoWrite* MakeWriteObjWithPtr(const K& key, typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void Remove(const K& key);

	virtual void RefCountInc(void);
	virtual void RefCountDec(void);
	virtual int  GetRefCount(void) const;

	virtual void Release(void) const;

	virtual bool ReadOnly(void) const;

	virtual void RegisterPC(clsPC* pc) const;

private:
	static char* TableName(void);

	void LoadStatMap();

	int m_RefCount;

	romTransporter& m_Transporter;
	rfmTable m_Table;

	int m_Oid;

	omiBtree<K, romAgentMapKey2ObjStat> m_StatMap;

	omiBtreeIterator<K, romAgentMapKey2ObjStat> m_Iter;

	// Disabled.
	romAgentMapKey2Obj<K>& operator= (const romAgentMapKey2Obj<K>&);
	romAgentMapKey2Obj(const romAgentMapKey2Obj<K>&);
};

#endif