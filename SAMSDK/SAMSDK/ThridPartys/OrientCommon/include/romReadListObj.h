#ifndef romReadListObj_h
#define romReadListObj_h

// Begin local includes
#include <typTypeTag.h>
#include <clsReadListObj.h>
#include <rfmTable.h>
// End local includes

class rfmHandle;
class romTransporter;

class romReadListObj : public clsReadListObj
{
public:

	romReadListObj(romTransporter& transporter, const rfmHandle& handle, int columns = 1);
	virtual ~romReadListObj();

	virtual int Size(void);
	virtual int Columns(void);
	virtual int Next(void);

	virtual void* ReadObjPtr(typTypeTag cid);
	virtual const clsIntCOW* ReadObjCow(typTypeTag cid);
	virtual clsMementoRead* MakeReadObj(void);

private:

	// Data members
	romTransporter& m_Transporter;
	rfmTable m_Table;
	rfmRow m_Row;
	int m_Columns;

private:
	// Disabled.
	romReadListObj& operator= (const romReadListObj&);
	romReadListObj(const romReadListObj&);
};

#endif