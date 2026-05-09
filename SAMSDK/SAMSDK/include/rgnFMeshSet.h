/* -*- mode: c++ -*- */
#ifndef rgnFMeshSet_h
#define rgnFMeshSet_h

//
// Includes
//


// Begin local includes

#include <omuVarrayInt.h>
#include <rgnFSet.h>

// Forward Declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class rgnFMeshSet : public rgnFSet
{
    friend class rgmSetCatalog;

public:
    // Destuctor
    virtual ~rgnFMeshSet();

public:
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:
    // Messaging/Database interface
    rgnFMeshSet(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

protected:

    //////////////////////////////////////////////////////////////////
    // This 4*N integer array contains the data for N mesh members
    // Each member record consists of 4 integers
    //
    // 1. bme_CType (Component type) BmeNode/BmeEdge/BmeFace/BmeElement,
    // 2. pagenum (i.e. instId) of the mesh
    // 3. Id that identifies the particular element/node/face/edge
    // 4. Surface type (bme_SurfType) if applicable
    //
    omuVarrayInt _ids; // 496 Persistent IDs of meshes
    rgnCDimBits _dim; // 528, 132

    bool allMembersExist;       //  532, optimization flag

    //////////////////////////////////////////
    // Operators (hidden) with no definition
    bool operator==(const rgnFMeshSet&) const;
    bool operator!=(const rgnFMeshSet&) const;

private:

    clsUid m_ClsUid; // 536
    clsUid m_IdsClsUid; // 544
};

// Do not use accessor name is mutated in featurelist
//#include <ftrAccessor.h>
//typedef ftrAccessor<rgnFMeshSet>rgnFMeshSetAC;

#endif  // #ifdef rgnFMeshSet_h