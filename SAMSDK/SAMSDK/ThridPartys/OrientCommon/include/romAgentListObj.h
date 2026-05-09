#ifndef romAgentListObj_h
#define romAgentListObj_h

#include <cowListInt.h>
#include <clsAgentListObj.h>
#include <rfmTable.h>
// End local includes

class clsMementoWrite;
class romTransporter;

class romAgentListObj : public clsAgentListObj
{
public:
	romAgentListObj(romTransporter& transporter, int oid);
	romAgentListObj(romTransporter& transporter, int oid, const rfmHandle& handle);

	inline rfmHandle Handle(void) { return m_Table.Handle(); };
	inline void Clear(void) { m_Table.Truncate(0); }

	virtual ~romAgentListObj();

	virtual int Size(void);

	virtual const clsIntCOW* Get(int index, typTypeTag baseCid);

	virtual int Snap(void);
	virtual void Flush(void);

	virtual int DoWrite(int index);
	virtual void SetDirty(int index);

	virtual clsMementoWrite* MakeWriteObj(int index, typTypeTag cid, const clsUid& uid);
	virtual clsMementoWrite* MakeWriteObjWithPtr(int index, typTypeTag cid, const clsUid& uid, const void* objPtr);

	virtual void RefCountInc(void);
	virtual void RefCountDec(void);
	virtual int  GetRefCount(void) const;

	virtual void Release(void) const;

	virtual int ReadOnly(void) const;

	virtual void RegisterPC(clsPC* pc) const;

private:

	int m_RefCount;

	romTransporter& m_Transporter;
	rfmTable m_Table;
	const rfmRow* m_Row;

	int m_Oid;

	cowListInt m_StatList;

	// Disabled.
	romAgentListObj& operator= (const romAgentListObj&);
	romAgentListObj(const romAgentListObj&);
};

#endif