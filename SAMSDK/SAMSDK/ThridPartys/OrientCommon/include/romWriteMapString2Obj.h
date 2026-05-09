#ifndef romWriteMapString2Obj_h
#define romWriteMapString2Obj_h

// Begin local includes

#include <typTypeTag.h>
#include <QString>
#include <clsWriteMapString2Obj.h>
#include <rfmHandle.h>
#include <rfmTable.h>

// End local includes

class romTransporter;

class romWriteMapString2Obj : public clsWriteMapString2Obj
{
public:

	romWriteMapString2Obj(romTransporter& transporter);
	romWriteMapString2Obj(romTransporter& transporter, rfmHandle);
	virtual ~romWriteMapString2Obj();

	inline rfmHandle Handle(void) { return m_Table.Handle(); };

	virtual clsMementoWrite* MakeWriteObj(const QString& key, typTypeTag cid, const clsUid& uid);
	virtual clsMementoWrite* MakeWriteObjWithPtr(const QString& key, typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(const QString& key, typTypeTag cid);

private:

	// Data members
	romTransporter& m_Transporter;
	rfmTable m_Table;

private:
	// Disabled.
	romWriteMapString2Obj& operator= (const romWriteMapString2Obj&);
	romWriteMapString2Obj(const romWriteMapString2Obj&);
};

#endif