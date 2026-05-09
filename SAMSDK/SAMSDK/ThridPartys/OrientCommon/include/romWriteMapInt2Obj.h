#ifndef romWriteMapInt2Obj_h
#define romWriteMapInt2Obj_h

// Begin local includes

#include <typTypeTag.h>
#include <QString>
#include <clsWriteMapInt2Obj.h>
#include <rfmHandle.h>
#include <rfmTable.h>

// End local includes

class romTransporter;

class romWriteMapInt2Obj : public clsWriteMapInt2Obj
{
public:

	romWriteMapInt2Obj(romTransporter& transporter);
	romWriteMapInt2Obj(romTransporter& transporter, rfmHandle);
	virtual ~romWriteMapInt2Obj();

	inline rfmHandle Handle(void) { return m_Table.Handle(); };

	virtual clsMementoWrite* MakeWriteObj(const int& key, typTypeTag cid, const clsUid& uid);
	virtual clsMementoWrite* MakeWriteObjWithPtr(const int& key, typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(const int& key, typTypeTag cid);

private:

	// Data members
	romTransporter& m_Transporter;
	rfmTable m_Table;

private:
	// Disabled.
	romWriteMapInt2Obj& operator= (const romWriteMapInt2Obj&);
	romWriteMapInt2Obj(const romWriteMapInt2Obj&);
};

#endif
