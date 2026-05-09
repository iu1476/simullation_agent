#ifndef idbMementoWrite_h
#define idbMementoWrite_h

///////////////////////////////////////////////////////////////////////////////
//
//
// Description:
//   
//
// Modification history:
//
// This class derives from clsMementoWrite.  It is used to write persistent information
// to the ipc socket filter.  The information is written to the socket when the memento is flushed.
// It works by buffering the data as it is being written so that persistent data can be written 
// independent of data order.  The data is buffered and sent to the ipc as follows:
// 1.  Buffer of primitive types. i.e. ints, floats
// 2.  A map of string data members.
// 3.  A base class pointer (possibly 0)
// 4.  A map of member object mementos
// 5.  A pointer to a collection reader (possibly 0)
////////////////////////////////////////////////////////////////////////// */

// Begin local includes

#include <typTypeTag.h>

#include <clsMementoWrite.h>

#include <clsFieldHandle.h>
#include <clsCollectionType.h>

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

#include <clsReadIntTableInt.h>

#include <clsWriteMapString2Int.h>
#include <clsWriteMapString2Uint.h>
#include <clsWriteMapString2Float.h>
#include <clsWriteMapString2Double.h>
#include <clsWriteMapString2String.h>
#include <cowBtreeStringInt.h>
#include <cowMapString2String.h>
#include <cowBtree.h>


// End local includes

class QString;
class bioOfilter;

class clsWriteListObj;
class clsWriteListCollection;
class clsWriteMapInt2Obj;
class clsWriteMapInt2Collection;
class clsWriteMapString2Obj;
class clsWriteMapString2Collection;
class clsClassRegistrar;
class clsWriteCollectionBase;
class clsAgentBlob;
class idbAgentBlob;

class idbMementoWrite;

typedef idbMementoWrite* idbMementoWriteP;
COWBTREE_DECL(QString, idbMementoWriteP, objectWriteMementoMap);

class idbMementoWrite : public clsMementoWrite
{
public:

    idbMementoWrite(bioOfilter&, const clsClassRegistrar&, typTypeTag cid, const void* ptr = NULL, bool hasValue = true);

    typTypeTag ClassId() const { return m_ClassID; }


    virtual ~idbMementoWrite();

    // signifies if memento ownership passed to visitor for deletion
    virtual bool NeedsDeletion() const;

    virtual int FieldIsPresent(const clsFieldHandle& fieldHandle) const;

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

    virtual void WriteEnumAsInt(const clsFieldHandle& fieldHandle, const int& data);

    // The following methods return collection writers that manage the
    // outputting of the collection to the filter.  We have two kinds of collections,
    // lists or maps.  We also have two kinds of maps string based or integer based.
    // Therefore the collections fall into the following categories:
    // 1. List of primitives i.e. ints, floats
    // 2. Lists of objects
    // 3. Map of strings to primitives
    // 4. Map of strings to objects
    // 5. Map of integers to primitives
    // 6. Map of integers to objects.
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

    virtual clsWriteMapString2Double* MakeWriteMapString2Prim(const double& flag);
    virtual clsWriteMapString2Float* MakeWriteMapString2Prim(const float& flag);
    virtual clsWriteMapString2Int* MakeWriteMapString2Prim(const int& flag);
    virtual clsWriteMapString2String* MakeWriteMapString2Prim(const QString& flag);
    virtual clsWriteMapString2Uint* MakeWriteMapString2Prim(const unsigned int& flag);

    // Since the collection is always written immediately to the filter, agents to
    // defer writing the collection are not needed so these methods are not implemented
    virtual clsAgentMapInt2Obj* MakeAgentMapInt2Obj(void);
    virtual clsAgentMapString2Obj* MakeAgentMapString2Obj(void);
    virtual clsAgentListObj* MakeAgentListObj(void);

    virtual clsAgentListBool* MakeAgentListBool(int columns);
    virtual clsAgentListDouble* MakeAgentListDouble(int columns);
    virtual clsAgentListFloat* MakeAgentListFloat(int columns);
    virtual clsAgentListInt* MakeAgentListInt(int columns);
    virtual clsAgentListString* MakeAgentListString(int columns);
    virtual clsAgentListUint* MakeAgentListUint(int columns);
    
    virtual clsAgentBlob* MakeAgentBlob();

    virtual void CheckCollectionType(clsCollectionType colType, const QString& fieldName) const;

    // control output to the ofilter
    // output will be as follows:
    //	1. output the class id for the memento
    //	2. output the primitive buffer
    //	3. output the string in the string map in sorted order
    //	4. if base memento, call flush on base class
    //	5. for each of the objects in the object map (in sorted order), call flush
    void Flush();

private:

    void SetClassId(typTypeTag tt) { m_ClassID = tt; }

    // Disabled.
    idbMementoWrite& operator= (const idbMementoWrite&);
    idbMementoWrite(const idbMementoWrite&);

    bioOfilter& ofilt; // 8, 1
    typTypeTag m_ClassID; // 16, 4
    const void* objectPtr; // 24, 3
    bool hasValue; // 32, 32
    idbMementoWrite* baseMemento;    // 40, 5 pointer to memento for base class 0 if no base
    cowBtreeStringInt offsetMap;	    // 48, 48 primitive member offset map
    cowMapString2String memberStringMap;    // 64, 64 map of member strings
    objectWriteMementoMap memberObjMap;    // 88 map of member objects' mementos (includes aggregates)
    char* primBuffer;		    // 112, 14 buffer to hold primitive data
    uint bufferSize; // 120, 30
    const clsClassRegistrar& reg; // 128, 16
    clsWriteCollectionBase* collectionPtr; // 136, 17
    idbAgentBlob* agentBlob; // 144, 18
};

#endif