/* -*- mode: c++ -*- */
#ifndef rgnFMeshSidedSet_h
#define rgnFMeshSidedSet_h

//
// Includes
//

#include <assert.h>

// Begin local includes

#include <omuVarrayPtr.h>
#include <omuVarrayInt.h>
#include <bdoTypes.h>
#include <rgnFMeshSet.h>
#include <typTypeTag.h>
#include <gdyTypes.h>
#include <clsUid.h>

// Forward Declarations
class aioostream;
class gmeMesh;
class gmeRegenerationData;
class gdyCompositeHitSet;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


//
// Class definition
//

class rgnFMeshSidedSet : public rgnFMeshSet
{
public:
    // Destuctor
    virtual ~rgnFMeshSidedSet();

public:
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    //////////////////////////////////////////
    // Operators (hidden) with no definition
    bool operator==(const rgnFMeshSidedSet&) const;
    bool operator!=(const rgnFMeshSidedSet&) const;

public:

    // Messaging/Database interface
    rgnFMeshSidedSet(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


// Do not use accessor name is mutated in featurelist
//#include <ftrAccessor.h>
//typedef ftrAccessor<rgnFMeshSidedSet>rgnFMeshSidedSetAC;

#endif  // #ifdef rgnFMeshSidedSet_h