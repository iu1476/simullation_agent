#ifndef romReadMapString2Obj_h
#define romReadMapString2Obj_h

// Begin local includes
#include <typTypeTag.h>
#include <clsReadMapString2Obj.h>
#include <rfmTable.h>
#include <rfmRow.h>
// End local includes

class rfmHandle;
class romTransporter;

class romReadMapString2Obj : public clsReadMapString2Obj
{
public:

	romReadMapString2Obj(romTransporter& transporter, const rfmHandle& handle);
	virtual ~romReadMapString2Obj();


	virtual int Next(void);
	virtual QString ReadKey(void);

	//virtual void* ReadObjPtr(typTypeTag cid);
	virtual const clsIntCOW* ReadObjCow(typTypeTag cid);
	virtual clsMementoRead* MakeReadObj(void);

private:

	// Data members
	romTransporter& m_Transporter;
	rfmTable m_Table;
	rfmRow m_Row;

private:
	// Disabled.
	romReadMapString2Obj& operator= (const romReadMapString2Obj&);
	romReadMapString2Obj(const romReadMapString2Obj&);
};

#endif