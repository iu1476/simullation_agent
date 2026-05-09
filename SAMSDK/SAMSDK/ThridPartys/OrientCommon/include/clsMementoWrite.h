#ifndef clsMementoWrite_h
#define clsMementoWrite_h

// Begin local includes

#include <typTypeTag.h>

#include <clsIntCOW.h>

#include <clsWriteListInt.h>
#include <clsWriteListUint.h>
#include <clsWriteListFloat.h>
#include <clsWriteListDouble.h>
#include <clsWriteListString.h>
#include <clsWriteListBool.h>

#include <clsWriteMapInt2Int.h>
#include <clsWriteMapInt2Uint.h>
#include <clsWriteMapInt2Float.h>
#include <clsWriteMapInt2Double.h>
#include <clsWriteMapInt2String.h>

#include <clsWriteIntTableInt.h>

#include <clsWriteMapString2Int.h>
#include <clsWriteMapString2Uint.h>
#include <clsWriteMapString2Float.h>
#include <clsWriteMapString2Double.h>
#include <clsWriteMapString2String.h>

#include <clsAgentProxy.h>
#include <clsAgentMapInt2Obj.h>
#include <clsAgentMapString2Obj.h>
#include <clsAgentListObj.h>

#include <clsAgentListBool.h>
#include <clsAgentListDouble.h>
#include <clsAgentListFloat.h>
#include <clsAgentListInt.h>
#include <clsAgentListString.h>
#include <clsAgentListUint.h>

#include <clsCollectionType.h>
#include <clsFieldHandle.h>

// End local includes

class QString;

class clsWriteListObj;
class clsWriteListCollection;
class clsWriteMapInt2Obj;
class clsWriteMapInt2Collection;
class clsWriteMapString2Obj;
class clsWriteMapString2Collection;

class clsAgentBlob;
class clsAgentProxy;

class clsUid;

class clsMementoWrite
{
public:
	virtual ~clsMementoWrite();

	// sginifies if memento ownership passed to visitor for deletion
	virtual bool NeedsDeletion() const;

	virtual int FieldIsPresent(const clsFieldHandle& fieldHandle) const = 0;

	// These are used to create a memento.  They are applied to the
	// parent to create a child memento.
	virtual clsMementoWrite* MakeWriteObjWithPtr(const clsFieldHandle& fieldHandle, typTypeTag cid, const clsUid& uid, const void* objPtr) = 0;
	virtual clsMementoWrite* MakeWriteObj(const clsFieldHandle& fieldHandle, typTypeTag cid, const clsUid& uid, const clsIntCOW* objCow) = 0;
	virtual clsMementoWrite* MakeBaseWriteObj(typTypeTag baseCid, const clsUid& uid) = 0;

	virtual void WriteNullObj(const clsFieldHandle& fieldHandle) = 0;

	// These are applied to a visitor to write memento field data.
	virtual void Write(const clsFieldHandle& fieldHandle, const bool& data) = 0;
	virtual void Write(const clsFieldHandle& fieldHandle, const char& data) = 0;
	virtual void Write(const clsFieldHandle& fieldHandle, const unsigned char& data) = 0;
	virtual void Write(const clsFieldHandle& fieldHandle, const short& data) = 0;
	virtual void Write(const clsFieldHandle& fieldHandle, const unsigned short& data) = 0;
	virtual void Write(const clsFieldHandle& fieldHandle, const int& data) = 0;
	virtual void Write(const clsFieldHandle& fieldHandle, const unsigned int& data) = 0;
	virtual void Write(const clsFieldHandle& fieldHandle, const float& data) = 0;
	virtual void Write(const clsFieldHandle& fieldHandle, const double& data) = 0;
	virtual void Write(const clsFieldHandle& fieldHandle, const QString& data) = 0;

	virtual void WriteEnumAsInt(const clsFieldHandle& fieldHandle, const int& data) = 0;

	// A memento may be for an object in an internal collection table.
	// Rows in this table invariably hold handles to tables that hold
	// the items in the collection.  The collection object may be
	// thought of as a regular object with a variable number of
	// attributes.
	//
	// These return an agent for a collection that manages the
	// collection item table.  These agents are used to implement the
	// collection interface object mechanisms.
	virtual clsWriteListObj* MakeWriteListObj(int columns = 1) = 0;

	virtual clsWriteMapInt2Obj* MakeWriteMapInt2Obj(void) = 0;
	virtual clsWriteMapInt2Obj* MakeAltWriteMapInt2Obj(void) = 0;

	virtual clsWriteMapString2Obj* MakeWriteMapString2Obj(void) = 0;

	// Collections of primitives.
	virtual clsWriteListInt* MakeWriteListPrim(const int& flag, int columns = 1) = 0;
	virtual clsWriteListUint* MakeWriteListPrim(const unsigned int& flag, int columns = 1) = 0;
	virtual clsWriteListDouble* MakeWriteListPrim(const double& flag, int columns = 1) = 0;
	virtual clsWriteListFloat* MakeWriteListPrim(const float& flag, int columns = 1) = 0;
	virtual clsWriteListString* MakeWriteListPrim(const QString& flag, int columns = 1) = 0;
	virtual clsWriteListBool* MakeWriteListPrim(const bool& flag, int columns = 1) = 0;

	virtual clsWriteMapInt2Double* MakeWriteMapInt2Prim(const double& flag) = 0;
	virtual clsWriteMapInt2Float* MakeWriteMapInt2Prim(const float& flag) = 0;
	virtual clsWriteMapInt2Int* MakeWriteMapInt2Prim(const int& flag) = 0;
	virtual clsWriteMapInt2String* MakeWriteMapInt2Prim(const QString& flag) = 0;
	virtual clsWriteMapInt2Uint* MakeWriteMapInt2Prim(const unsigned int& flag) = 0;

	virtual clsWriteIntTableInt* MakeWriteIntTableInt(const int& flag) = 0;

	virtual clsWriteMapInt2Double* MakeAltWriteMapInt2Prim(const double& flag) = 0;
	virtual clsWriteMapInt2Float* MakeAltWriteMapInt2Prim(const float& flag) = 0;
	virtual clsWriteMapInt2Int* MakeAltWriteMapInt2Prim(const int& flag) = 0;
	virtual clsWriteMapInt2String* MakeAltWriteMapInt2Prim(const QString& flag) = 0;
	virtual clsWriteMapInt2Uint* MakeAltWriteMapInt2Prim(const unsigned int& flag) = 0;

	virtual clsWriteMapString2Double* MakeWriteMapString2Prim(const double& flag) = 0;
	virtual clsWriteMapString2Float* MakeWriteMapString2Prim(const float& flag) = 0;
	virtual clsWriteMapString2Int* MakeWriteMapString2Prim(const int& flag) = 0;
	virtual clsWriteMapString2String* MakeWriteMapString2Prim(const QString& flag) = 0;
	virtual clsWriteMapString2Uint* MakeWriteMapString2Prim(const unsigned int& flag) = 0;

	// Collections may be handled just like regular objects.  These
	// methods return agents that provide the means to make collections
	// behave like objects and provide deferred reads and writes.
	virtual clsAgentMapInt2Obj* MakeAgentMapInt2Obj(void) = 0;
	virtual clsAgentMapString2Obj* MakeAgentMapString2Obj(void) = 0;
	virtual clsAgentListObj* MakeAgentListObj(void) = 0;

	virtual clsAgentListBool* MakeAgentListBool(int columns) = 0;
	virtual clsAgentListDouble* MakeAgentListDouble(int columns) = 0;
	virtual clsAgentListFloat* MakeAgentListFloat(int columns) = 0;
	virtual clsAgentListInt* MakeAgentListInt(int columns) = 0;
	virtual clsAgentListString* MakeAgentListString(int columns) = 0;
	virtual clsAgentListUint* MakeAgentListUint(int columns) = 0;

	virtual clsAgentBlob* MakeAgentBlob() = 0;

	virtual void CheckCollectionType(clsCollectionType colType, const QString& fieldName) const = 0;
	
	// Fast copy from source into fieldHandle of this memento.
	virtual bool CopyBranch(clsAgentProxy* source, const clsFieldHandle& fieldHandle);
	
	// Add methods for using/removing ptr barns during writing of proxy.  
	virtual void StartSharedPtrOutput();
	virtual void EndSharedPtrOutput();

};

#endif