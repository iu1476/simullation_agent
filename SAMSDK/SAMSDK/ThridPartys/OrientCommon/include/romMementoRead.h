#ifndef romMementoRead_h
#define romMementoRead_h

// Begin local includes
#include <typTypeTag.h>

#include <QString>
#include <clsMementoRead.h>

#include <clsFieldHandle.h>

#include <clsReadListInt.h>
#include <clsReadListUint.h>
#include <clsReadListFloat.h>
#include <clsReadListDouble.h>
#include <clsReadListString.h>
#include <clsReadListBool.h>

#include <clsReadMapInt2Int.h>
#include <clsReadMapInt2Uint.h>
#include <clsReadMapInt2Float.h>
#include <clsReadMapInt2Double.h>
#include <clsReadMapInt2String.h>

#include <clsReadIntTableInt.h>

#include <clsReadMapString2Int.h>
#include <clsReadMapString2Uint.h>
#include <clsReadMapString2Float.h>
#include <clsReadMapString2Double.h>
#include <clsReadMapString2String.h>

#include <clsIntCOW.h>
#include <clsUid.h>

#include <rfmHandle.h>
#include <rfmRow.h>
// End local includes

class QString;

class clsClassId;

class clsReadListObj;
class clsReadMapInt2Obj;
class clsReadMapString2Obj;

class romTransporter;
class romClassBag;

class rfmRow;

class romMementoRead : public clsMementoRead
{
public:

	romMementoRead(romTransporter& transporter, typTypeTag cid, int oid, const clsUid& uid);

	virtual ~romMementoRead();

	romTransporter& Transporter(void) { return m_Transporter; };

	virtual const QString& DbId(void) const;

	virtual const clsUid& GetUid(void) const;

	virtual int FieldIsPresent(const clsFieldHandle& fieldHandle) const;
	virtual int DataIsPresent(const clsFieldHandle& fieldHandle) const;
	virtual int ObjIsPresent(const clsFieldHandle& fieldHandle) const;

	// These are used to create a memento.  They are applied to the
	// parent to create a child memento.
	virtual clsMementoRead* MakeReadObj(const clsFieldHandle& fieldHandle);
	virtual clsMementoRead* MakeBaseReadObj(void);

	// These access primitive memento fields.
	virtual bool              Read(const clsFieldHandle& fieldHandle, const bool& flag);
	virtual char              Read(const clsFieldHandle& fieldHandle, const char& flag);
	virtual unsigned char     Read(const clsFieldHandle& fieldHandle, const unsigned char& flag);
	virtual short             Read(const clsFieldHandle& fieldHandle, const short& flag);
	virtual unsigned short    Read(const clsFieldHandle& fieldHandle, const unsigned short& flag);
	virtual int               Read(const clsFieldHandle& fieldHandle, const int& flag);
	virtual unsigned int      Read(const clsFieldHandle& fieldHandle, const unsigned int& flag);
	virtual float             Read(const clsFieldHandle& fieldHandle, const float& flag);
	virtual double            Read(const clsFieldHandle& fieldHandle, const double& flag);
	virtual QString        Read(const clsFieldHandle& fieldHandle, const QString& flag);

	virtual int               ReadEnumAsInt(const clsFieldHandle& fieldHandle);

	// An attribute may be an object.  These get that object and return
	// a pointer to it or a cow_COW holding it.
	virtual void* ReadObjPtr(const clsFieldHandle& fieldHandle, typTypeTag cid);
	virtual const clsIntCOW* ReadObjCow(const clsFieldHandle& fieldHandle, typTypeTag cid);

	// A memento may be for an object in an internal collection table.
	// Rows in this table invariably hold handles to tables that hold
	// the items in the collection.  The collection object may be
	// thought of as a regular object with a variable number of
	// attributes.
	//
	// These return an agent for a collection that manages the
	// collection item table.  These agents are used to implement the
	// collection interface object mechanisms.
	virtual clsReadListObj* MakeReadListObj(void);

	virtual clsReadMapInt2Obj* MakeReadMapInt2Obj(void);
	virtual clsReadMapInt2Obj* MakeAltReadMapInt2Obj(void);

	virtual clsReadMapString2Obj* MakeReadMapString2Obj(void);

	// Collections of primitives.
	virtual clsReadListInt* MakeReadListPrim(const int& flag);
	virtual clsReadListUint* MakeReadListPrim(const unsigned int& flag);
	virtual clsReadListDouble* MakeReadListPrim(const double& flag);
	virtual clsReadListFloat* MakeReadListPrim(const float& flag);
	virtual clsReadListString* MakeReadListPrim(const QString& flag);
	virtual clsReadListBool* MakeReadListPrim(const bool& flag);

	virtual clsReadMapInt2Double* MakeReadMapInt2Prim(const double& flag);
	virtual clsReadMapInt2Float* MakeReadMapInt2Prim(const float& flag);
	virtual clsReadMapInt2Int* MakeReadMapInt2Prim(const int& flag);
	virtual clsReadMapInt2String* MakeReadMapInt2Prim(const QString& flag);
	virtual clsReadMapInt2Uint* MakeReadMapInt2Prim(const unsigned int& flag);

	virtual clsReadIntTableInt* MakeReadIntTableInt(const int& flag);

	virtual clsReadMapInt2Double* MakeAltReadMapInt2Prim(const double& flag);
	virtual clsReadMapInt2Float* MakeAltReadMapInt2Prim(const float& flag);
	virtual clsReadMapInt2Int* MakeAltReadMapInt2Prim(const int& flag);
	virtual clsReadMapInt2String* MakeAltReadMapInt2Prim(const QString& flag);
	virtual clsReadMapInt2Uint* MakeAltReadMapInt2Prim(const unsigned int& flag);

	virtual clsReadIntTableInt* MakeAltReadIntTableInt(const int& flag);

	virtual clsReadMapString2Double* MakeReadMapString2Prim(const double& flag);
	virtual clsReadMapString2Float* MakeReadMapString2Prim(const float& flag);
	virtual clsReadMapString2Int* MakeReadMapString2Prim(const int& flag);
	virtual clsReadMapString2String* MakeReadMapString2Prim(const QString& flag);
	virtual clsReadMapString2Uint* MakeReadMapString2Prim(const unsigned int& flag);

	// Collections may be handled just like regular objects.  These
	// methods return agents that provide the means to make collections
	// behave like objects and provide deferred reads and writes.
	virtual clsAgentMapInt2Obj* MakeAgentMapInt2Obj();
	virtual clsAgentMapString2Obj* MakeAgentMapString2Obj();
	virtual clsAgentListObj* MakeAgentListObj();

	virtual clsAgentListBool* MakeAgentListBool();
	virtual clsAgentListDouble* MakeAgentListDouble();
	virtual clsAgentListFloat* MakeAgentListFloat();
	virtual clsAgentListInt* MakeAgentListInt();
	virtual clsAgentListString* MakeAgentListString();
	virtual clsAgentListUint* MakeAgentListUint();

	virtual clsAgentBlob* MakeAgentBlob();
	virtual clsAgentProxy* MakeAgentProxy(const clsFieldHandle& fieldHandle, typTypeTag cid);

private:
	rfmHandle ReadHandle(const QString& name);
	int ReadColumns(const QString& name);

	// Data members
	romTransporter& m_Transporter; // 8, 1
	const romClassBag& m_ClassBag; // 16, 2
	rfmRow m_Row; // 24, 3
	typTypeTag m_ClassID; // 32, 8
	clsUid m_Uid; // 

	// Disabled.
	romMementoRead& operator= (const romMementoRead&);
	romMementoRead(const romMementoRead&);
};

#endif