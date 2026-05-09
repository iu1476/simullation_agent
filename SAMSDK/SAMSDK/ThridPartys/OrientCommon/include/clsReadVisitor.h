#ifndef clsReadVisitor_h
#define clsReadVisitor_h

// Begin local includes
#include <typTypeTag.h>

#include <clsIntCOW.h>
#include <clsMementoRead.h>
#include <clsAgentMapInt2Obj.h>
#include <clsAgentMapString2Obj.h>
#include <clsAgentListObj.h>

#include <clsAgentListBool.h>
#include <clsAgentListDouble.h>
#include <clsAgentListFloat.h>
#include <clsAgentListInt.h>
#include <clsAgentListString.h>
#include <clsAgentListUint.h>

#include <clsUid.h>

#include <clsFieldHandle.h>
// End local includes

#define CLS_READ_BASE(VISITOR)                      clsReadVisitor(VISITOR)

#define CLS_READ_PRIM(VISITOR,TYPE,MEMBER)          VISITOR.Read(#MEMBER,(TYPE)0)
#define CLS_READ_PRIM_I(VISITOR,TYPE,MEMBER)        VISITOR.Read(clsFieldHandle(#MEMBER,e_ ## MEMBER),(TYPE)0)

#define CLS_READ_STRING(VISITOR,MEMBER)             VISITOR.Read(#MEMBER,(QString)"")
#define CLS_READ_STRING_I(VISITOR,MEMBER)           VISITOR.Read(clsFieldHandle(#MEMBER,e_ ## MEMBER),(QString)"")

#define CLS_READ_ENUM(VISITOR,MEMBER)               VISITOR.Read(#MEMBER,(QString)"")
#define CLS_READ_ENUM_I(VISITOR,MEMBER)             VISITOR.Read(clsFieldHandle(#MEMBER,e_ ## MEMBER),(QString)"")

#define CLS_READ_ENUM_AS_INT(VISITOR,TYPE,MEMBER)   static_cast<TYPE>(VISITOR.ReadEnumAsInt(#MEMBER))
#define CLS_READ_ENUM_AS_INT_I(VISITOR,TYPE,MEMBER) static_cast<TYPE>(VISITOR.ReadEnumAsInt(clsFieldHandle(#MEMBER,e_ ## MEMBER)))

#define CLS_READ_OBJP(VISITOR,TYPE,MEMBER)          static_cast<TYPE*>(VISITOR.ReadObjPtr(#MEMBER, TYPE::TypeId()))
#define CLS_READ_OBJP_I(VISITOR,TYPE,MEMBER)        static_cast<TYPE*>(VISITOR.ReadObjPtr(clsFieldHandle(#MEMBER,e_ ## MEMBER), TYPE::TypeId()))

#define CLS_READ_COW(VISITOR,COWTYPE,TYPE,MEMBER)   *reinterpret_cast<const COWTYPE*>(VISITOR.ReadObjCow(#MEMBER, TYPE::TypeId()))
#define CLS_READ_COW_I(VISITOR,COWTYPE,TYPE,MEMBER) *reinterpret_cast<const COWTYPE*>(VISITOR.ReadObjCow(clsFieldHandle(#MEMBER,e_ ## MEMBER), TYPE::TypeId()))

#define CLS_READ_OBJ(VISITOR,MEMBER)                clsReadVisitor(VISITOR, #MEMBER)
#define CLS_READ_OBJ_I(VISITOR,MEMBER)              clsReadVisitor(VISITOR, clsFieldHandle(#MEMBER,e_ ## MEMBER))

//#define CLS_READ_OBJ_DEF(VISITOR,MEMBER,TYPE)       VISITOR.ObjIsPresent(#MEMBER)?TYPE(clsReadVisitor(VISITOR, #MEMBER)):TYPE()
//#define CLS_READ_OBJ_DEF_I(VISITOR,MEMBER,TYPE)     VISITOR.ObjIsPresent(clsFieldHandle(#MEMBER,e_ ## MEMBER))?TYPE(clsReadVisitor(VISITOR, clsFieldHandle(#MEMBER,e_ ## MEMBER))):TYPE()


class QString;

class clsReadVisitor
{
public:
	clsReadVisitor(const clsReadVisitor& rv, const clsFieldHandle& fieldHandle);
	clsReadVisitor(const clsReadVisitor& rv);
	clsReadVisitor(clsMementoRead* mem);
	~clsReadVisitor();

	QString DbId(void) const;

	const clsUid GetUid() const;

	int FieldIsPresent(const clsFieldHandle& fieldHandle) const;
	int DataIsPresent(const clsFieldHandle& fieldHandle) const;
	int ObjIsPresent(const clsFieldHandle& fieldHandle) const { if (m_Memento == 0) return 0; return m_Memento->ObjIsPresent(fieldHandle); };

	// These are used to create a memento.  They are applied to the
	// parent to create a memento for a child visitor.
	inline clsMementoRead* MakeReadObj(const clsFieldHandle& fieldHandle) const { return m_Memento->MakeReadObj(fieldHandle); };
	inline clsMementoRead* MakeBaseReadObj(void) const { return m_Memento->MakeBaseReadObj(); };

	// These are applied to a visitor to access memento field data.
	inline bool               Read(const clsFieldHandle& fieldHandle, const bool& flag) const { return m_Memento->Read(fieldHandle, flag); };
	inline char               Read(const clsFieldHandle& fieldHandle, const char& flag) const { return m_Memento->Read(fieldHandle, flag); };
	inline unsigned char      Read(const clsFieldHandle& fieldHandle, const unsigned char& flag) const { return m_Memento->Read(fieldHandle, flag); };
	inline short              Read(const clsFieldHandle& fieldHandle, const short& flag) const { return m_Memento->Read(fieldHandle, flag); };
	inline unsigned short     Read(const clsFieldHandle& fieldHandle, const unsigned short& flag) const { return m_Memento->Read(fieldHandle, flag); };
	inline int                Read(const clsFieldHandle& fieldHandle, const int& flag) const { return m_Memento->Read(fieldHandle, flag); };
	inline unsigned int       Read(const clsFieldHandle& fieldHandle, const unsigned int& flag) const { return m_Memento->Read(fieldHandle, flag); };
	inline float              Read(const clsFieldHandle& fieldHandle, const float& flag) const { return m_Memento->Read(fieldHandle, flag); };
	inline double             Read(const clsFieldHandle& fieldHandle, const double& flag) const { return m_Memento->Read(fieldHandle, flag); };
	inline QString			  Read(const clsFieldHandle& fieldHandle, const QString& flag) const { return m_Memento->Read(fieldHandle, flag); };

	inline int                ReadEnumAsInt(const clsFieldHandle& fieldHandle) const { return m_Memento->ReadEnumAsInt(fieldHandle); };

	// An attribute may be an object.  These get that object and return
	// a pointer to it or a cow_COW holding it.
	inline const clsIntCOW* ReadObjCow(const clsFieldHandle& fieldHandle, typTypeTag cid) const { return m_Memento->ReadObjCow(fieldHandle, cid); };

	// DANGER, Will Robinson!
	//
	// Using this method can really screw things up.  The
	// database allocates the object but does not own it.  The
	// client must delete the object.  However, the client
	// should not delete the object before clearing the
	// CowBarn in this manner:
	//
	//   <transporter>.CowBarn().Clear()
	//
	// It is safer to use the above method to get a cow_COW to
	// the object and replace all naked pointers with that
	// cow_COW.
	//
	inline void* ReadObjPtr(const clsFieldHandle& fieldHandle, typTypeTag cid) const { return m_Memento->ReadObjPtr(fieldHandle, cid); };

	// A visitor can refer to a collection.  Specifically, that is an
	// object in an internal collection table.  Rows in this table
	// invariably hold handles to tables that hold the items in the
	// collection.  The collection object may be thought of as a regular
	// object with a variable number of attributes.
	//
	// These return an agent for a collection that manages the
	// collection item table.  These agents are used to implement the
	// collection interface object mechanisms.
	inline clsReadListObj* MakeReadListObj(void) const { return m_Memento->MakeReadListObj(); };

	inline clsReadMapInt2Obj* MakeReadMapInt2Obj(void) const { return m_Memento->MakeReadMapInt2Obj(); };
	inline clsReadMapInt2Obj* MakeAltReadMapInt2Obj(void) const { return m_Memento->MakeAltReadMapInt2Obj(); };

	inline clsReadMapString2Obj* MakeReadMapString2Obj(void) const { return m_Memento->MakeReadMapString2Obj(); };

	// Collections of primitives.
	inline clsReadListPrim<int>* MakeReadListPrim(const int& flag) const { return m_Memento->MakeReadListPrim(flag); }
	inline clsReadListPrim<float>* MakeReadListPrim(const float& flag) const { return m_Memento->MakeReadListPrim(flag); }
	inline clsReadListPrim<double>* MakeReadListPrim(const double& flag) const { return m_Memento->MakeReadListPrim(flag); }
	inline clsReadListPrim<unsigned int>* MakeReadListPrim(const unsigned int& flag) const { return m_Memento->MakeReadListPrim(flag); }
	inline clsReadListPrim<QString>* MakeReadListPrim(const QString& flag) const { return m_Memento->MakeReadListPrim(flag); }
	inline clsReadListPrim<bool>* MakeReadListPrim(const bool& flag) const { return m_Memento->MakeReadListPrim(flag); }

	inline clsReadMapInt2Prim<int>* MakeReadMapInt2Prim(const int& flag) const { return m_Memento->MakeReadMapInt2Prim(flag); }
	inline clsReadMapInt2Prim<float>* MakeReadMapInt2Prim(const float& flag) const { return m_Memento->MakeReadMapInt2Prim(flag); }
	inline clsReadMapInt2Prim<double>* MakeReadMapInt2Prim(const double& flag) const { return m_Memento->MakeReadMapInt2Prim(flag); }
	inline clsReadMapInt2Prim<unsigned int>* MakeReadMapInt2Prim(const unsigned int& flag) const { return m_Memento->MakeReadMapInt2Prim(flag); }
	inline clsReadMapInt2Prim<QString>* MakeReadMapInt2Prim(const QString& flag) const { return m_Memento->MakeReadMapInt2Prim(flag); }

	inline clsReadIntTableInt* MakeReadIntTableInt(const int& flag) const { return m_Memento->MakeReadIntTableInt(flag); }

	inline clsReadMapInt2Prim<int>* MakeAltReadMapInt2Prim(const int& flag) const { return m_Memento->MakeAltReadMapInt2Prim(flag); }
	inline clsReadMapInt2Prim<float>* MakeAltReadMapInt2Prim(const float& flag) const { return m_Memento->MakeAltReadMapInt2Prim(flag); }
	inline clsReadMapInt2Prim<double>* MakeAltReadMapInt2Prim(const double& flag) const { return m_Memento->MakeAltReadMapInt2Prim(flag); }
	inline clsReadMapInt2Prim<unsigned int>* MakeAltReadMapInt2Prim(const unsigned int& flag) const { return m_Memento->MakeAltReadMapInt2Prim(flag); }
	inline clsReadMapInt2Prim<QString>* MakeAltReadMapInt2Prim(const QString& flag) const { return m_Memento->MakeAltReadMapInt2Prim(flag); }

	inline clsReadMapString2Prim<int>* MakeReadMapString2Prim(const int& flag) const { return m_Memento->MakeReadMapString2Prim(flag); }
	inline clsReadMapString2Prim<float>* MakeReadMapString2Prim(const float& flag) const { return m_Memento->MakeReadMapString2Prim(flag); }
	inline clsReadMapString2Prim<double>* MakeReadMapString2Prim(const double& flag) const { return m_Memento->MakeReadMapString2Prim(flag); }
	inline clsReadMapString2Prim<unsigned int>* MakeReadMapString2Prim(const unsigned int& flag) const { return m_Memento->MakeReadMapString2Prim(flag); }
	inline clsReadMapString2Prim<QString>* MakeReadMapString2Prim(const QString& flag) const { return m_Memento->MakeReadMapString2Prim(flag); }

	// Collections may be handled just like regular objects.  These
	// methods return agents that provide the means to make collections
	// behave like objects and provide deferred reads and writes.
	inline clsAgentMapInt2Obj* MakeAgent(clsAgentMapInt2Obj* flag) const { return m_Memento->MakeAgentMapInt2Obj(); };
	inline clsAgentMapString2Obj* MakeAgent(clsAgentMapString2Obj* flag) const { return m_Memento->MakeAgentMapString2Obj(); };
	inline clsAgentListObj* MakeAgent(clsAgentListObj* flag) const { return m_Memento->MakeAgentListObj(); };

	inline clsAgentListBool* MakeAgent(clsAgentListBool* flag) const { return m_Memento->MakeAgentListBool(); };
	inline clsAgentListDouble* MakeAgent(clsAgentListDouble* flag) const { return m_Memento->MakeAgentListDouble(); };
	inline clsAgentListFloat* MakeAgent(clsAgentListFloat* flag) const { return m_Memento->MakeAgentListFloat(); };
	inline clsAgentListInt* MakeAgent(clsAgentListInt* flag) const { return m_Memento->MakeAgentListInt(); };
	inline clsAgentListString* MakeAgent(clsAgentListString* flag) const { return m_Memento->MakeAgentListString(); };
	inline clsAgentListUint* MakeAgent(clsAgentListUint* flag) const { return m_Memento->MakeAgentListUint(); };
	
	// Agent for objects with deferred reading
	inline clsAgentProxy* MakeAgentProxy(const clsFieldHandle& fieldHandle, typTypeTag clsID) const { return m_Memento->MakeAgentProxy(fieldHandle, clsID); }

private:
	clsMementoRead* m_Memento;
};

#endif