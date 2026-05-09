#ifndef romMementoWrite_h
#define romMementoWrite_h

// Begin local includes

#include <typTypeTag.h>

#include <clsMementoWrite.h>

#include <clsFieldHandle.h>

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

/* todo
#include <clsReadIntTableInt.h>
*/
#include <clsWriteMapString2Int.h>
#include <clsWriteMapString2Uint.h>
#include <clsWriteMapString2Float.h>
#include <clsWriteMapString2Double.h>
#include <clsWriteMapString2String.h>

#include <rfmRow.h>
// End local includes

class QString;

class clsWriteListObj;
class clsWriteListCollection;
class clsWriteMapInt2Obj;
class clsWriteMapInt2Collection;
class clsWriteMapString2Obj;
class clsWriteMapString2Collection;

class romTransporter;
class romClassBag;
class romPtrBarn;

class rfmHandle;
class rfmRow;

class romMementoWrite : public clsMementoWrite
{
public:

	romMementoWrite(romTransporter& transporter, typTypeTag cid, int oid = -1);

	virtual ~romMementoWrite();

	int Oid(void) const;

	virtual int FieldIsPresent(const clsFieldHandle& fieldHandle) const;

	romTransporter& Transporter(void) { return m_Transporter; };

	// These are used to create a memento.  They are applied to the
	// parent to create a child memento.
	virtual clsMementoWrite* MakeWriteObjWithPtr(const clsFieldHandle& fieldHandle, typTypeTag cid, const clsUid& uid, const void* objPtr);
	virtual clsMementoWrite* MakeWriteObj(const clsFieldHandle& fieldHandle, typTypeTag cid, const clsUid& uid, const clsIntCOW* objCow);
	virtual clsMementoWrite* MakeBaseWriteObj(typTypeTag baseCid, const clsUid& uid);

	virtual void WriteNullObj(const clsFieldHandle& fieldHandle);

	// These are applied to a visitor to write memento field data.
	virtual void Write(const clsFieldHandle& fieldHandle, const bool& data);
	virtual void Write(const clsFieldHandle& fieldHandle, const char& data);
	virtual void Write(const clsFieldHandle& fieldHandle, const unsigned char& data);
	virtual void Write(const clsFieldHandle& fieldHandle, const short& data);
	virtual void Write(const clsFieldHandle& fieldHandle, const unsigned short& data);
	virtual void Write(const clsFieldHandle& fieldHandle, const int& data);
	virtual void Write(const clsFieldHandle& fieldHandle, const unsigned int& data);
	virtual void Write(const clsFieldHandle& fieldHandle, const float& data);
	virtual void Write(const clsFieldHandle& fieldHandle, const double& data);
	virtual void Write(const clsFieldHandle& fieldHandle, const QString& data);

	// rom-specific object write  
	void Write(const clsFieldHandle& fieldHandle, typTypeTag cid, int oid);

	virtual void   WriteEnumAsInt(const clsFieldHandle& fieldHandle, const int& data);

	// A memento may be for an object in an internal collection table.
	// Rows in this table invariably hold handles to tables that hold
	// the items in the collection.  The collection object may be
	// thought of as a regular object with a variable number of
	// attributes.
	//
	// These return an agent for a collection that manages the
	// collection item table.  These agents are used to implement the
	// collection interface object mechanisms.
	virtual clsWriteListObj* MakeWriteListObj(int columns = 1);

	virtual clsWriteMapInt2Obj* MakeWriteMapInt2Obj(void);
	virtual clsWriteMapInt2Obj* MakeAltWriteMapInt2Obj(void);

	virtual clsWriteMapString2Obj* MakeWriteMapString2Obj(void);

	// Collections of primitives.
	virtual clsWriteListInt* MakeWriteListPrim(const int& flag, int columns = 1);
	virtual clsWriteListUint* MakeWriteListPrim(const unsigned int& flag, int columns = 1);
	virtual clsWriteListDouble* MakeWriteListPrim(const double& flag, int columns = 1);
	virtual clsWriteListFloat* MakeWriteListPrim(const float& flag, int columns = 1);
	virtual clsWriteListString* MakeWriteListPrim(const QString& flag, int columns = 1);
	virtual clsWriteListBool* MakeWriteListPrim(const bool& flag, int columns = 1);

	virtual clsWriteMapInt2Double* MakeWriteMapInt2Prim(const double& flag);
	virtual clsWriteMapInt2Float* MakeWriteMapInt2Prim(const float& flag);
	virtual clsWriteMapInt2Int* MakeWriteMapInt2Prim(const int& flag);
	virtual clsWriteMapInt2String* MakeWriteMapInt2Prim(const QString& flag);
	virtual clsWriteMapInt2Uint* MakeWriteMapInt2Prim(const unsigned int& flag);

	virtual clsWriteIntTableInt* MakeWriteIntTableInt(const int& flag);

	virtual clsWriteMapInt2Double* MakeAltWriteMapInt2Prim(const double& flag);
	virtual clsWriteMapInt2Float* MakeAltWriteMapInt2Prim(const float& flag);
	virtual clsWriteMapInt2Int* MakeAltWriteMapInt2Prim(const int& flag);
	virtual clsWriteMapInt2String* MakeAltWriteMapInt2Prim(const QString& flag);
	virtual clsWriteMapInt2Uint* MakeAltWriteMapInt2Prim(const unsigned int& flag);

	virtual clsWriteIntTableInt* MakeAltWriteIntTableInt(const int& flag);

	virtual clsWriteMapString2Double* MakeWriteMapString2Prim(const double& flag);
	virtual clsWriteMapString2Float* MakeWriteMapString2Prim(const float& flag);
	virtual clsWriteMapString2Int* MakeWriteMapString2Prim(const int& flag);
	virtual clsWriteMapString2String* MakeWriteMapString2Prim(const QString& flag);
	virtual clsWriteMapString2Uint* MakeWriteMapString2Prim(const unsigned int& flag);

	// Collections may be handled just like regular objects.  These
	// methods return agents that provide the means to make collections
	// behave like objects and provide deferred reads and writes.
	virtual clsAgentMapInt2Obj*    MakeAgentMapInt2Obj(void);
	virtual clsAgentMapString2Obj* MakeAgentMapString2Obj(void);
	virtual clsAgentListObj*       MakeAgentListObj(void);

	virtual clsAgentListBool*      MakeAgentListBool(int columns = 1);
	virtual clsAgentListDouble*    MakeAgentListDouble(int columns = 1);
	virtual clsAgentListFloat*     MakeAgentListFloat(int columns = 1);
	virtual clsAgentListInt*       MakeAgentListInt(int columns = 1);
	virtual clsAgentListString*    MakeAgentListString(int columns = 1);
	virtual clsAgentListUint*      MakeAgentListUint(int columns = 1);

	virtual clsAgentBlob*          MakeAgentBlob();

	virtual void CheckCollectionType(clsCollectionType colType, const QString& fieldName) const;

	virtual bool CopyBranch(clsAgentProxy* source, const clsFieldHandle& fieldHandle);

	void NeuterString(const clsFieldHandle& fieldHandle, const QString& newString);

	// Add methods for using/removing ptr barns during writing of proxy.  
	virtual void StartSharedPtrOutput();
	virtual void EndSharedPtrOutput();

private:
	romMementoWrite* MakeWriteObjImpl(typTypeTag cid, const clsUid& uid);
	void EndSharedPtrOutputImpl();

	//void WriteHandleAndColumns (const rfmHandle& data, int columns = 1);

	// Data members
	romTransporter& m_Transporter; // 8, 1
	const romClassBag& m_ClassBag; // 16, 2
	rfmRow m_Row; // 24, 3
	typTypeTag m_ClassID; // 32, 8
	romPtrBarn* m_PtrBarn; // 40, 5

	// Disabled.
	romMementoWrite& operator= (const romMementoWrite&);
	romMementoWrite(const romMementoWrite&);
};

#endif