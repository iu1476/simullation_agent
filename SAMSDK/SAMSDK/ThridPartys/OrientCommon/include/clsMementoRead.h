#ifndef clsMementoRead_h
#define clsMementoRead_h

#include <typTypeTag.h>

#include <QString>

#include <clsIntCOW.h>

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
#include <clsAgentMapInt2Obj.h>
#include <clsAgentMapString2Obj.h>
#include <clsAgentListObj.h>

#include <clsAgentListBool.h>
#include <clsAgentListDouble.h>
#include <clsAgentListFloat.h>
#include <clsAgentListInt.h>
#include <clsAgentListString.h>
#include <clsAgentListUint.h>
#include <clsAgentProxy.h>

#include <clsFieldHandle.h>
// End local includes

class clsReadListObj;
class clsReadMapInt2Obj;
class clsReadMapString2Obj;

class clsAgentBlob;

class clsUid;

class clsMementoRead
{
public:
	virtual ~clsMementoRead();

	// signifies if memento ownership passed to visitor for deletion
	virtual bool NeedsDeletion() const;

	virtual const QString& DbId(void) const = 0;

	virtual const clsUid& GetUid(void) const = 0;

	virtual int FieldIsPresent(const clsFieldHandle& fieldHandle) const = 0;
	virtual int DataIsPresent(const clsFieldHandle& fieldHandle) const = 0;
	virtual int ObjIsPresent(const clsFieldHandle& fieldHandle) const = 0;

	// These are used to create a memento.  They are applied to the
	// parent to create a child memento.
	virtual clsMementoRead* MakeReadObj(const clsFieldHandle& fieldHandle) = 0;
	virtual clsMementoRead* MakeBaseReadObj(void) = 0;

	// These access primitive memento fields.
	virtual bool                          Read(const clsFieldHandle& fieldHandle, const bool& flag) = 0;
	virtual char                          Read(const clsFieldHandle& fieldHandle, const char& flag) = 0;
	virtual unsigned char                 Read(const clsFieldHandle& fieldHandle, const unsigned char& flag) = 0;
	virtual short                         Read(const clsFieldHandle& fieldHandle, const short& flag) = 0;
	virtual unsigned short                Read(const clsFieldHandle& fieldHandle, const unsigned short& flag) = 0;
	virtual int                           Read(const clsFieldHandle& fieldHandle, const int& flag) = 0;
	virtual unsigned int                  Read(const clsFieldHandle& fieldHandle, const unsigned int& flag) = 0;
	virtual float                         Read(const clsFieldHandle& fieldHandle, const float& flag) = 0;
	virtual double                        Read(const clsFieldHandle& fieldHandle, const double& flag) = 0;
	virtual QString                    Read(const clsFieldHandle& fieldHandle, const QString& flag) = 0;

	virtual int                           ReadEnumAsInt(const clsFieldHandle& fieldHandle) = 0;

	// An attribute may be an object.  These get that object and return
	// a pointer to it or a cow_COW holding it.
	virtual void* ReadObjPtr(const clsFieldHandle& fieldHandle, typTypeTag cid) = 0;
	virtual const clsIntCOW* ReadObjCow(const clsFieldHandle& fieldHandle, typTypeTag cid) = 0;

	// A memento may be for an object in an internal collection table.
	// Rows in this table invariably hold handles to tables that hold
	// the items in the collection.  The collection object may be
	// thought of as a regular object with a variable number of
	// attributes.
	//
	// These return an agent for a collection that manages the
	// collection item table.  These agents are used to implement the
	// collection interface object mechanisms.
	virtual clsReadListObj* MakeReadListObj(void) = 0;

	virtual clsReadMapInt2Obj* MakeReadMapInt2Obj(void) = 0;
	virtual clsReadMapInt2Obj* MakeAltReadMapInt2Obj(void) = 0;

	virtual clsReadMapString2Obj* MakeReadMapString2Obj(void) = 0;
	
	// Collections of primitives.
	virtual clsReadListInt* MakeReadListPrim(const int& flag) = 0;
	virtual clsReadListUint* MakeReadListPrim(const unsigned int& flag) = 0;
	virtual clsReadListDouble* MakeReadListPrim(const double& flag) = 0;
	virtual clsReadListFloat* MakeReadListPrim(const float& flag) = 0;
	virtual clsReadListString* MakeReadListPrim(const QString& flag) = 0;
	virtual clsReadListBool* MakeReadListPrim(const bool& flag) = 0;

	virtual clsReadMapInt2Double* MakeReadMapInt2Prim(const double& flag) = 0;
	virtual clsReadMapInt2Float* MakeReadMapInt2Prim(const float& flag) = 0;
	virtual clsReadMapInt2Int* MakeReadMapInt2Prim(const int& flag) = 0;
	virtual clsReadMapInt2String* MakeReadMapInt2Prim(const QString& flag) = 0;
	virtual clsReadMapInt2Uint* MakeReadMapInt2Prim(const unsigned int& flag) = 0;

	virtual clsReadIntTableInt* MakeReadIntTableInt(const int& flag) = 0;

	virtual clsReadMapInt2Double* MakeAltReadMapInt2Prim(const double& flag) = 0;
	virtual clsReadMapInt2Float* MakeAltReadMapInt2Prim(const float& flag) = 0;
	virtual clsReadMapInt2Int* MakeAltReadMapInt2Prim(const int& flag) = 0;
	virtual clsReadMapInt2String* MakeAltReadMapInt2Prim(const QString& flag) = 0;
	virtual clsReadMapInt2Uint* MakeAltReadMapInt2Prim(const unsigned int& flag) = 0;

	virtual clsReadMapString2Double* MakeReadMapString2Prim(const double& flag) = 0;
	virtual clsReadMapString2Float* MakeReadMapString2Prim(const float& flag) = 0;
	virtual clsReadMapString2Int* MakeReadMapString2Prim(const int& flag) = 0;
	virtual clsReadMapString2String* MakeReadMapString2Prim(const QString& flag) = 0;
	virtual clsReadMapString2Uint* MakeReadMapString2Prim(const unsigned int& flag) = 0;

	// Collections may be handled just like regular objects.  These
	// methods return agents that provide the means to make collections
	// behave like objects and provide deferred reads and writes.
	virtual clsAgentMapInt2Obj* MakeAgentMapInt2Obj() = 0;
	virtual clsAgentMapString2Obj* MakeAgentMapString2Obj() = 0;
	virtual clsAgentListObj* MakeAgentListObj() = 0;

	virtual clsAgentListBool* MakeAgentListBool() = 0;
	virtual clsAgentListDouble* MakeAgentListDouble() = 0;
	virtual clsAgentListFloat* MakeAgentListFloat() = 0;
	virtual clsAgentListInt* MakeAgentListInt() = 0;
	virtual clsAgentListString* MakeAgentListString() = 0;
	virtual clsAgentListUint* MakeAgentListUint() = 0;

	virtual clsAgentBlob* MakeAgentBlob() = 0;
	virtual clsAgentProxy* MakeAgentProxy(const clsFieldHandle& fieldHandle, typTypeTag cid) = 0;
};

#endif