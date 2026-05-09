#ifndef romReadMapInt2Obj_h
#define romReadMapInt2Obj_h

// Begin local includes
#include <typTypeTag.h>
#include <clsReadMapInt2Obj.h>
#include <rfmTable.h>
#include <rfmRow.h>
// End local includes

class rfmHandle;
class romTransporter;

class romReadMapInt2Obj : public clsReadMapInt2Obj
{
public:

	romReadMapInt2Obj(romTransporter& transporter, const rfmHandle& handle);
	virtual ~romReadMapInt2Obj();

	virtual int Next(void);
	virtual int ReadKey(void);

	virtual void* ReadObjPtr(typTypeTag cid);
	virtual const clsIntCOW* ReadObjCow(typTypeTag cid);
	virtual clsMementoRead* MakeReadObj(void);

private:

	// Data members
	romTransporter& m_Transporter;
	rfmTable m_Table;
	rfmRow m_Row;

private:
	// Disabled.
	romReadMapInt2Obj& operator= (const romReadMapInt2Obj&);
	romReadMapInt2Obj(const romReadMapInt2Obj&);

};

#endif