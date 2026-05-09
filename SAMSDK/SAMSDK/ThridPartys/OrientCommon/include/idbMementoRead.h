#ifndef idbMementoRead_h
#define idbMementoRead_h

// Begin local includes

#include <typTypeTag.h>

#include <QString>

#include <clsIntCOW.h>
#include <clsUid.h>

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

/*todo
#include <clsAgentMapInt2Obj.h>
#include <clsAgentMapString2Obj.h>
#include <clsAgentListObj.h>

#include <clsAgentListBool.h>
#include <clsAgentListDouble.h>
#include <clsAgentListFloat.h>
#include <clsAgentListInt.h>
#include <clsAgentListString.h>
#include <clsAgentListUint.h>
*/
#include <cowBtreeStringInt.h>
#include <cowMapString2String.h>
#include <cowBtree.h>
#include <clsCollectionType.h>


// End local includes

class QString;
class bioIfilter;


class clsReadListObj;
class clsReadMapInt2Obj;
class clsReadMapString2Obj;
class clsUid;
class clsClassRegistrar;
class clsReadCollectionBase;
class clsAgentBlob;
class idbAgentBlob;

class idbMementoRead;

typedef idbMementoRead* idbMementoReadP;
COWBTREE_DECL(QString, idbMementoReadP, objectReadMementoMap);


class idbMementoRead : public clsMementoRead
{
public:

	idbMementoRead(bioIfilter&, const clsClassRegistrar&, typTypeTag cid, clsCollectionType = cls_ColNotACollectionT);
	typTypeTag ClassId() const { return m_ClassID; }
	bool HasValue() const { return hasValue; }


	virtual ~idbMementoRead();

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
	virtual bool                          Read(const clsFieldHandle& fieldHandle, const bool& flag);
	virtual char                          Read(const clsFieldHandle& fieldHandle, const char& flag);
	virtual unsigned char                 Read(const clsFieldHandle& fieldHandle, const unsigned char& flag);
	virtual short                         Read(const clsFieldHandle& fieldHandle, const short& flag);
	virtual unsigned short                Read(const clsFieldHandle& fieldHandle, const unsigned short& flag);
	virtual int                           Read(const clsFieldHandle& fieldHandle, const int& flag);
	virtual unsigned int                  Read(const clsFieldHandle& fieldHandle, const unsigned int& flag);
	virtual float                         Read(const clsFieldHandle& fieldHandle, const float& flag);
	virtual double                        Read(const clsFieldHandle& fieldHandle, const double& flag);
	virtual QString                    Read(const clsFieldHandle& fieldHandle, const QString& flag);

	virtual int                           ReadEnumAsInt(const clsFieldHandle& fieldHandle);

	// An attribute may be an object.  These get that object and return
	// a pointer to it or a cow_COW holding it.
	virtual void* ReadObjPtr(const clsFieldHandle& fieldHandle, typTypeTag cid);
	virtual const clsIntCOW* ReadObjCow(const clsFieldHandle& fieldHandle, typTypeTag cid);


	// The following methods return collection readers that manage the
	// reading of the collection from the filter.  A memento can only manage one
	// collection type so only one of the make collection methods will be called.
	// We have two kinds of collections, lists or maps.  
	// We also have two kinds of maps string based or integer based.
	// Therefore the collections fall into the following categories:
	// 1. List of primitives i.e. ints, floats
	// 2. Lists of objects
	// 3. Map of strings to primitives
	// 4. Map of strings to objects
	// 5. Map of integers to primitives
	// 6. Map of integers to objects.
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

	virtual clsReadMapString2Double* MakeReadMapString2Prim(const double& flag);
	virtual clsReadMapString2Float* MakeReadMapString2Prim(const float& flag);
	virtual clsReadMapString2Int* MakeReadMapString2Prim(const int& flag);
	virtual clsReadMapString2String* MakeReadMapString2Prim(const QString& flag);
	virtual clsReadMapString2Uint* MakeReadMapString2Prim(const unsigned int& flag);

	
	// Since the collection is always read immediately off the filter, agents to
	// defer reading the collection are not needed so these methods are not implemented
	virtual clsAgentMapInt2Obj*          MakeAgentMapInt2Obj();
	virtual clsAgentMapString2Obj*       MakeAgentMapString2Obj();
	virtual clsAgentListObj*             MakeAgentListObj();

	virtual clsAgentListBool*            MakeAgentListBool();
	virtual clsAgentListDouble*          MakeAgentListDouble();
	virtual clsAgentListFloat*           MakeAgentListFloat();
	virtual clsAgentListInt*             MakeAgentListInt();
	virtual clsAgentListString*          MakeAgentListString();
	virtual clsAgentListUint*            MakeAgentListUint();

	virtual clsAgentBlob*                MakeAgentBlob();
	virtual clsAgentProxy*               MakeAgentProxy(const clsFieldHandle& fieldHandle, typTypeTag cid);
	
	// methods to use ptr/marker log
	void* getObjectPtr() const { return objectPtr; }
	uint getMarker() const { return marker; }

private:


	void SetClassId(typTypeTag tt) { m_ClassID = tt; }


	// Disabled.
	idbMementoRead& operator= (const idbMementoRead&);
	idbMementoRead(const idbMementoRead&);

	bioIfilter& ifilt; // 8, 1
	QString dbId; // 16, 2;24, 3
	typTypeTag m_ClassID; // 32, 8
	clsUid m_uid; // 40
	idbMementoRead* baseMemento;    // 48, 6, pointer to memento for base class 0 if no base
	cowBtreeStringInt offsetMap;	    // 56,  primitive member offset map
	cowMapString2String memberStringMap;    // 72,  map of member strings
	objectReadMementoMap memberObjMap;    // map of member objects' mementos (includes aggregates)
	char* primBuffer;		    // 120, 15 buffer to hold primitive data
	uint bufferSize; // 128, 32
	const clsClassRegistrar& reg; // 136, 17
	clsCollectionType colType; // 144, 36
	idbAgentBlob* agentBlob; // 152, 19

	// A memento can only be a memento for a single type of collection 
	// so can hold on to collection reader as a base class.
	clsReadCollectionBase* collectionPtr; // 160, 20

	// Save cow ptr for deletion.  Only need to hang on to last one.  If need new one can delete old one.
	clsIntCOW* cowOfobj; // 168, 21

	// This is non-NULL only for ptrs saved in the log
	void* objectPtr; // 176, 22
	uint marker; // 184, 46


	// Flag that is false for NULL objects
	bool hasValue; // 188, 188
};

#endif