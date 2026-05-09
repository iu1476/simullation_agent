#ifndef romWriteListObj_h
#define romWriteListObj_h

// Begin local includes

#include <typTypeTag.h>

#include <QString>

#include <clsWriteListObj.h>

#include <rfmHandle.h>
#include <rfmTable.h>

// End local includes

class romTransporter;

class romWriteListObj : public clsWriteListObj
{
public:

	romWriteListObj(romTransporter& transporter);
	romWriteListObj(romTransporter& transporter, rfmHandle);
	virtual ~romWriteListObj();

	inline rfmHandle Handle(void) { return m_Table.Handle(); };

	virtual clsMementoWrite* MakeWriteObj(typTypeTag cid, const clsUid& uid);
	virtual clsMementoWrite* MakeWriteObjWithPtr(typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual void MakeNullObj(typTypeTag cid);

private:

	// Data members
	romTransporter& m_Transporter;
	rfmTable m_Table;

private:
	// Disabled.
	romWriteListObj& operator= (const romWriteListObj&);
	romWriteListObj(const romWriteListObj&);
};

#endif