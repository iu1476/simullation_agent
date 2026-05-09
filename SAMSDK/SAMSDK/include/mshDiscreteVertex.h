/* -*- mode: c++ -*- */
#ifndef mshDiscreteVertex_h
#define mshDiscreteVertex_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes

#include <typTypeTag.h>
#include <gmlIVertex.h>
#include <mshDiscreteEntity.h>
#include <clsUid.h>

//
// Constants
//

class mshNodeData;

class gmlVertexGI;

class geuVtxDescriptor;
class ftrFeature;
class gslPoint;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//


class mshDiscreteVertex : public mshDiscreteEntity
{
public:
    // Constructors, Destructor

    mshDiscreteVertex();
    mshDiscreteVertex(const uint index, const gmlVertexGI* vertex);
    mshDiscreteVertex(const uint index, const gmlVertexGI* vertex,
        const gslPoint& vrt_pt);
    mshDiscreteVertex(const mshDiscreteVertex&);
    ~mshDiscreteVertex();

    // Operators 

    mshDiscreteVertex& operator=(const mshDiscreteVertex&);
    bool operator==(const mshDiscreteVertex&) const;
    bool operator!=(const mshDiscreteVertex&) const;

    // Member functions

    void SetNodeIndex(const uint index);
    void SetGVertex(const gmlVertexGI*);
    void SetGVertex(const gmlVertexGI*,
        const gslPoint& vertex_pt);

    // verify the discrete vertex
    bool Verify(const mshNodeData* nodes) const;

    // update the discrete entities 
    bool Update(ftrFeatureList* fl, uint id);
    bool UpdateBackPointer();
    virtual void UpdateIdFromPtr();

    virtual uint GetGcId() const { return gVertexId; }

    virtual bool RewireNodeIds(const cowListInt& map);

    virtual void RemoveAndRewireNodeIds(const cowListInt& map);

    // print
    void Print() const;

    // Access functions

    uint NodeIndex() const;
    const gmlVertexGI* GVertex() const;

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
    mshDiscreteVertex* DeepCopy() const;

protected:

private:

    // the FE node on the vertex
    uint nodeIndex;

    const gmlVertexGI* gVertex;
    uint gVertexId;


public:

    // Messaging/Database interface
    mshDiscreteVertex(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


#endif  // #ifdef mshDiscreteVertex_h