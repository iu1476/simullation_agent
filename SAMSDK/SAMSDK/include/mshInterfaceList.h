/* -*- mode: c++ -*- */
#ifndef mshInterfaceList_h
#define mshInterfaceList_h

#ifdef InterfaceListPragma
#pragma interfaceList
#endif

//
// Includes
//


// Begin local includes

#include <typTypeTag.h>
#include <omuVarrayPtr.h>
#include <clsUid.h>

//
// Constants
//

//
// Class definition
//

class gmlFaceGI;
class ftrFeatureList;
class mshDiscreteFaceArray;
class mshDiscreteFace;
class mshInterface;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class mshInterfaceList
{
public:

    // Constructors, Destructor

    mshInterfaceList(const uint size = 16);
    mshInterfaceList(const mshInterfaceList&,
        const mshDiscreteFaceArray& org_dfl,
        const mshDiscreteFaceArray& new_dfl);
    virtual ~mshInterfaceList();

    // Operators

    bool operator==(const mshInterfaceList&) const;
    bool operator!=(const mshInterfaceList&) const;
    mshInterfaceList& operator=(const mshInterfaceList&);

    // Member functions

    void AddInterface(const mshDiscreteFace* df1,
        const mshDiscreteFace* df2);

    // remove - if exist - the interface associate with this face
    void RemoveInterface(const gmlFaceGI*);

    const mshInterface* GetInterface(const gmlFaceGI*) const;
    const mshInterface* GetInterface(const uint i) const;

    // update using the descriptors and the  given feature
    bool Update(ftrFeatureList* fl,
        uint id,
        const mshDiscreteFaceArray* dfl);

    virtual void UpdateIdsFromPtrs();

    // move the interfaces in org_interfaces using the discrete 
    // entities in dfl
    void MoveInterfaces(const mshDiscreteFaceArray* dfl,
        const mshInterfaceList* org_interfaces);

    void Rewire(const mshDiscreteFaceArray* dfl);

    uint NumInterfaces() const { return interfaces.Length(); }
    uint GetNumValidInterfaces()  const;

    void ClearAll() { interfaces.ClearAll(); }

    // Messaging/database interfaceList
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshInterfaceList* DeepCopy() const;


protected:


private:

    omuVarrayPtr interfaces;

public:

    // Messaging/Database interface
    mshInterfaceList(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    void DBWriteData(const clsWriteVisitor&) const;
    void DBReadData(const clsReadVisitor&);
    mshInterfaceList(const mshInterfaceList&);

    clsUid m_ClsUid;
    clsUid m_DataClsUid;
};


#endif  // #ifdef mshInterfaceList_h