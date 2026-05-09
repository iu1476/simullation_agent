#ifndef clsWriteVisitor_h
#define clsWriteVisitor_h

// Begin local includes

#include <typTypeTag.h>

#include <clsCtorDtorDefs.h>
#include <clsIntCOW.h>
#include <clsMementoWrite.h>
#include <clsWriteListObj.h>

#include <clsAgentMapInt2Obj.h>
#include <clsAgentMapString2Obj.h>
#include <clsAgentListObj.h>

#include <clsAgentListBool.h>
#include <clsAgentListDouble.h>
#include <clsAgentListFloat.h>
#include <clsAgentListInt.h>
#include <clsAgentListString.h>
#include <clsAgentListUint.h>

#include <clsFieldHandle.h>
#include <clsCollectionType.h>

// End local includes

#define CLS_WRITE_BASE(VISITOR,BASE)                BASE::DBWrite(clsWriteVisitor(VISITOR, BASE::TypeId()))
#define CLS_WRITE_BASE_I(VISITOR,BASE)              BASE::DBWrite(clsWriteVisitor(VISITOR, BASE::TypeId()))

#define CLS_WRITE_PRIM(VISITOR,MEMBER)              VISITOR.Write (#MEMBER, MEMBER)
#define CLS_WRITE_PRIM_I(VISITOR,MEMBER)            VISITOR.Write (clsFieldHandle(#MEMBER,e_ ## MEMBER), MEMBER)

#define CLS_WRITE_ENUM(VISITOR,MEMBER,PE)           {PE pe##PE##MEMBER(MEMBER);VISITOR.Write (#MEMBER, pe##PE##MEMBER.AsString());}
#define CLS_WRITE_ENUM_I(VISITOR,MEMBER,PE)         {PE pe##PE##MEMBER(MEMBER);VISITOR.Write (clsFieldHandle(#MEMBER,e_ ## MEMBER), pe##PE##MEMBER.AsString());}

#define CLS_WRITE_ENUM_AS_INT(VISITOR,MEMBER)       VISITOR.WriteEnumAsInt(#MEMBER, MEMBER)
#define CLS_WRITE_ENUM_AS_INT_I(VISITOR,MEMBER)     VISITOR.WriteEnumAsInt(clsFieldHandle(#MEMBER,e_ ## MEMBER), MEMBER)

#define CLS_WRITE_OBJ(VISITOR,MEMBER,OBJECT)        (OBJECT).DBWrite(clsWriteVisitor(VISITOR, #MEMBER))
#define CLS_WRITE_OBJ_I(VISITOR,MEMBER,OBJECT)      (OBJECT).DBWrite(clsWriteVisitor(VISITOR, clsFieldHandle(#MEMBER,e_ ## MEMBER)))

#define CLS_WRITE_OBJ_FORCED(VISITOR,MEMBER,OBJECT) CLS_WRITE_OBJ(VISITOR,MEMBER,OBJECT)
#define CLS_WRITE_OBJ_FORCED_I(VISITOR,MEMBER,OBJECT) CLS_WRITE_OBJ_I(VISITOR,MEMBER,OBJECT)

#define CLS_WRITE_OBJP(VISITOR,MEMBER)              if (MEMBER) (MEMBER)->DBWrite(clsWriteVisitor(VISITOR, #MEMBER, 0, MEMBER)); else VISITOR.WriteNullObj( #MEMBER )
#define CLS_WRITE_OBJP_I(VISITOR,MEMBER)            if (MEMBER) (MEMBER)->DBWrite(clsWriteVisitor(VISITOR, clsFieldHandle(#MEMBER,e_ ## MEMBER), 0, MEMBER)); else VISITOR.WriteNullObj( clsFieldHandle(#MEMBER,e_ ## MEMBER) )

#define CLS_WRITE_COW(VISITOR,MEMBER)               if ((MEMBER).HasValue()) (MEMBER).ConstGet().DBWrite(clsWriteVisitor(VISITOR, #MEMBER, reinterpret_cast<const clsIntCOW*>(&MEMBER))); else VISITOR.WriteNullObj( #MEMBER )
#define CLS_WRITE_COW_I(VISITOR,MEMBER)             if ((MEMBER).HasValue()) (MEMBER).ConstGet().DBWrite(clsWriteVisitor(VISITOR, clsFieldHandle(#MEMBER,e_ ## MEMBER), reinterpret_cast<const clsIntCOW*>(&MEMBER))); else VISITOR.WriteNullObj(clsFieldHandle(#MEMBER,e_ ## MEMBER))

#define CLS_WRITE_CHECK(VISITOR)                    if (!(VISITOR).StartWrite(TypeId(),m_ClsUid)) return;
#define CLS_WRITE_CHECK_I(VISITOR)                  if (!(VISITOR).StartWrite(TypeId(),m_ClsUid)) return;

class QString;
class clsAgentRequest;

class clsWriteVisitor
{
public:
    clsWriteVisitor(const clsWriteVisitor& wv,
        const clsFieldHandle& fieldHandle,
        const clsIntCOW* objCow = 0,
        const void* objPtr = 0);
    clsWriteVisitor(const clsWriteVisitor& wv, typTypeTag baseCid);
    clsWriteVisitor(clsMementoWrite* mem);
    clsWriteVisitor(const clsAgentRequest& request, const void* objPtr = 0);
    ~clsWriteVisitor();

    // When the visitor represents a regular object this method gets the
    // memento.  It determines if the object should actually be written.
    int StartWrite(typTypeTag cid, const clsUid& uid) const;

    int FieldIsPresent(const clsFieldHandle& fieldHandle) const;

    void CheckCollectionType(clsCollectionType colType) const;

    // These are used to create a memento.  They are applied to the
    // parent to create a memento for a child visitor.
    inline clsMementoWrite* MakeWriteObjWithPtr(const clsFieldHandle& fieldHandle, typTypeTag cid, const clsUid& uid, const void* objPtr) const { return m_Memento->MakeWriteObjWithPtr(fieldHandle, cid, uid, objPtr); };
    inline clsMementoWrite* MakeWriteObj(const clsFieldHandle& fieldHandle, typTypeTag cid, const clsUid& uid, const clsIntCOW* objCow) const { return m_Memento->MakeWriteObj(fieldHandle, cid, uid, objCow); };
    inline clsMementoWrite* MakeBaseWriteObj(typTypeTag cid, const clsUid& uid) const { return m_Memento->MakeBaseWriteObj(cid, uid); };

    inline void WriteNullObj(const clsFieldHandle& fieldHandle) const { m_Memento->WriteNullObj(fieldHandle); }

    // These are applied to a visitor to write memento field data.
    inline void Write(const clsFieldHandle& fieldHandle, const bool& data) const { m_Memento->Write(fieldHandle, data); };
    inline void Write(const clsFieldHandle& fieldHandle, const char& data) const { m_Memento->Write(fieldHandle, data); };
    inline void Write(const clsFieldHandle& fieldHandle, const unsigned char& data) const { m_Memento->Write(fieldHandle, data); };
    inline void Write(const clsFieldHandle& fieldHandle, const short& data) const { m_Memento->Write(fieldHandle, data); };
    inline void Write(const clsFieldHandle& fieldHandle, const unsigned short& data) const { m_Memento->Write(fieldHandle, data); };
    inline void Write(const clsFieldHandle& fieldHandle, const int& data) const { m_Memento->Write(fieldHandle, data); };
    inline void Write(const clsFieldHandle& fieldHandle, const unsigned int& data) const { m_Memento->Write(fieldHandle, data); };
    inline void Write(const clsFieldHandle& fieldHandle, const float& data) const { m_Memento->Write(fieldHandle, data); };
    inline void Write(const clsFieldHandle& fieldHandle, const double& data) const { m_Memento->Write(fieldHandle, data); };
    inline void Write(const clsFieldHandle& fieldHandle, const QString& data) const { m_Memento->Write(fieldHandle, data); };

    inline void WriteEnumAsInt(const clsFieldHandle& fieldHandle, int data) const { m_Memento->WriteEnumAsInt(fieldHandle, data); };
    // A visitor can refer to a collection.  Specifically, that is an
    // object in an internal collection table.  Rows in this table
    // invariably hold handles to tables that hold the items in the
    // collection.  The collection object may be thought of as a regular
    // object with a variable number of attributes.
    //
    // These return an agent for a collection that manages the
    // collection item table.  These agents are used to implement the
    // collection interface object mechanisms.
    inline clsWriteListObj* MakeWriteListObj(int columns = 1) const { return m_Memento->MakeWriteListObj(columns); };

    inline clsWriteMapInt2Obj* MakeWriteMapInt2Obj(void) const { return m_Memento->MakeWriteMapInt2Obj(); };
    inline clsWriteMapInt2Obj* MakeAltWriteMapInt2Obj(void) const { return m_Memento->MakeAltWriteMapInt2Obj(); };

    inline clsWriteMapString2Obj* MakeWriteMapString2Obj(void) const { return m_Memento->MakeWriteMapString2Obj(); };

    // Collections of primitives.
    inline clsWriteListPrim<int>* MakeWriteListPrim(const int& flag, int columns = 1) const { return m_Memento->MakeWriteListPrim(flag, columns); }
    inline clsWriteListPrim<float>* MakeWriteListPrim(const float& flag, int columns = 1) const { return m_Memento->MakeWriteListPrim(flag, columns); }
    inline clsWriteListPrim<double>* MakeWriteListPrim(const double& flag, int columns = 1) const { return m_Memento->MakeWriteListPrim(flag, columns); }
    inline clsWriteListPrim<unsigned int>* MakeWriteListPrim(const unsigned int& flag, int columns = 1) const { return m_Memento->MakeWriteListPrim(flag, columns); }
    inline clsWriteListPrim<QString>* MakeWriteListPrim(const QString& flag, int columns = 1) const { return m_Memento->MakeWriteListPrim(flag, columns); }
    inline clsWriteListPrim<bool>* MakeWriteListPrim(const bool& flag, int columns = 1) const { return m_Memento->MakeWriteListPrim(flag, columns); }

    inline clsWriteMapInt2Prim<int>* MakeWriteMapInt2Prim(const int& flag) const { return m_Memento->MakeWriteMapInt2Prim(flag); }
    inline clsWriteMapInt2Prim<float>* MakeWriteMapInt2Prim(const float& flag) const { return m_Memento->MakeWriteMapInt2Prim(flag); }
    inline clsWriteMapInt2Prim<double>* MakeWriteMapInt2Prim(const double& flag) const { return m_Memento->MakeWriteMapInt2Prim(flag); }
    inline clsWriteMapInt2Prim<unsigned int>* MakeWriteMapInt2Prim(const unsigned int& flag) const { return m_Memento->MakeWriteMapInt2Prim(flag); }
    inline clsWriteMapInt2Prim<QString>* MakeWriteMapInt2Prim(const QString& flag) const { return m_Memento->MakeWriteMapInt2Prim(flag); }

    inline clsWriteIntTableInt* MakeWriteIntTableInt(const int& flag) const { return m_Memento->MakeWriteIntTableInt(flag); }

    inline clsWriteMapInt2Prim<int>* MakeAltWriteMapInt2Prim(const int& flag) const { return m_Memento->MakeAltWriteMapInt2Prim(flag); }
    inline clsWriteMapInt2Prim<float>* MakeAltWriteMapInt2Prim(const float& flag) const { return m_Memento->MakeAltWriteMapInt2Prim(flag); }
    inline clsWriteMapInt2Prim<double>* MakeAltWriteMapInt2Prim(const double& flag) const { return m_Memento->MakeAltWriteMapInt2Prim(flag); }
    inline clsWriteMapInt2Prim<unsigned int>* MakeAltWriteMapInt2Prim(const unsigned int& flag) const { return m_Memento->MakeAltWriteMapInt2Prim(flag); }
    inline clsWriteMapInt2Prim<QString>* MakeAltWriteMapInt2Prim(const QString& flag) const { return m_Memento->MakeAltWriteMapInt2Prim(flag); }

    inline clsWriteMapString2Prim<int>* MakeWriteMapString2Prim(const int& flag) const { return m_Memento->MakeWriteMapString2Prim(flag); }
    inline clsWriteMapString2Prim<float>* MakeWriteMapString2Prim(const float& flag) const { return m_Memento->MakeWriteMapString2Prim(flag); }
    inline clsWriteMapString2Prim<double>* MakeWriteMapString2Prim(const double& flag) const { return m_Memento->MakeWriteMapString2Prim(flag); }
    inline clsWriteMapString2Prim<unsigned int>* MakeWriteMapString2Prim(const unsigned int& flag) const { return m_Memento->MakeWriteMapString2Prim(flag); }
    inline clsWriteMapString2Prim<QString>* MakeWriteMapString2Prim(const QString& flag) const { return m_Memento->MakeWriteMapString2Prim(flag); }

    // Collections may be handled just like regular objects.  These
    // methods return agents that provide the means to make collections
    // behave like objects and provide deferred reads and writes.
    inline clsAgentMapInt2Obj* MakeAgent(clsAgentMapInt2Obj* flag) const { return m_Memento->MakeAgentMapInt2Obj(); };
    inline clsAgentMapString2Obj* MakeAgent(clsAgentMapString2Obj* flag) const { return m_Memento->MakeAgentMapString2Obj(); };
    inline clsAgentListObj* MakeAgent(clsAgentListObj* flag) const { return m_Memento->MakeAgentListObj(); };

    inline clsAgentListBool* MakeAgent(clsAgentListBool* flag, int columns = 1) const { return m_Memento->MakeAgentListBool(columns); };
    inline clsAgentListDouble* MakeAgent(clsAgentListDouble* flag, int columns = 1) const { return m_Memento->MakeAgentListDouble(columns); };
    inline clsAgentListFloat* MakeAgent(clsAgentListFloat* flag, int columns = 1) const { return m_Memento->MakeAgentListFloat(columns); };
    inline clsAgentListInt* MakeAgent(clsAgentListInt* flag, int columns = 1) const { return m_Memento->MakeAgentListInt(columns); };
    inline clsAgentListString* MakeAgent(clsAgentListString* flag, int columns = 1) const { return m_Memento->MakeAgentListString(columns); };
    inline clsAgentListUint* MakeAgent(clsAgentListUint* flag, int columns = 1) const { return m_Memento->MakeAgentListUint(columns); };
    
    inline clsMementoWrite* ParentMemento() const { return m_ParentVisitor->m_Memento; };

    inline bool CopyBranch(clsAgentProxy* source, const clsFieldHandle& fieldHandle) const { return m_Memento->CopyBranch(source, fieldHandle); }


    // Add method for forwarding use of ptr barns during writing of proxy.  
    // Ptr use is remove when visitor is destructed
    inline void StartSharedPtrOutput() { m_useSharedPtr = true; }

private:
    const clsWriteVisitor* m_ParentVisitor; // 0, 0
    const clsFieldHandle m_MyFieldHandle; // 8, 2; 16, 2; 24, 3
    typTypeTag m_BaseCid; // 32, 8
    const clsIntCOW* m_ObjCow; // 40, 5
    const void* m_Ptr; // 48, 6
    bool m_useSharedPtr; // 56, 56

    clsMementoWrite* m_Memento; // 64, 8
    const clsAgentRequest* m_Request; // 72, 9
};

#endif