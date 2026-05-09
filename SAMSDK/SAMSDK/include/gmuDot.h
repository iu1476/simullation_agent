/* -*- mode: c++ -*- */
#ifndef gmuDot_h
#define gmuDot_h

//
// Includes
//


// Begin local includes
#include <gslDot.h>
#include <typTypeTag.h>
#include <gmlIVertex.h>
#include <gmlIFace.h>
#include <gmlICoedge.h>
#include <clsxp1DArrayListUint.h>
#include <clsUid.h>


class gslVector;
class gmlVertexGI;
class gmlCoedgeGI;
class gmlFaceGI;
class gmlInterestingPoint;
class geuVtxDescriptor;
class geuEdgeDescriptor;
class geuFaceDescriptor;
class ftrEvaluatedRep;
class ftrFeatureList;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Constants
//

//
// Class definition
//

class gmuDot : public gslDot
{
public:
    // Constructors, Destructor
    // from vertex
    gmuDot(const gmlIVertex&,                   // FROC_VERTEX method
        const ftrFeatureList&);
    // need to call Regenerate before retrieving any data
    gmuDot(const geuVtxDescriptor& vtxDesc,
        const ftrFeatureList&);

    gmuDot(const gmlICoedge&,		// gslFROM_EDGE_PARAM 
        const double,
        const ftrFeatureList&);
    gmuDot(			     // On Face dimensioned off 2 edges
        const gmlIFace&,
        const gmlICoedge&,
        const gmlICoedge&,
        const gslPoint*,
        const ftrFeatureList&);

    // from interesting point
    gmuDot(const gmlInterestingPoint*,   	// gslFROM_INTEREST_POINT
        uint instId,
        const ftrFeatureList&);
    // need to call Regenerate before retrieving any data
    gmuDot(const ftrFeatureList& flist,
        const geuEdgeDescriptor& edgeDesc,
        caxIPRules ipRule);


    gmuDot(const gmuDot&);
    gmuDot& operator=(const gmuDot&);

    ~gmuDot();

    virtual gslDot* Copy() const;

    virtual void SetGeometryData(double param, double d1, double d2);
    virtual void GetGeometryData(double& param, double& d1, double& d2)const;

    virtual int NmrParents() const;
    virtual int GetNthParentId(int i) const;

    /// Cannot always evaluate correct id. Asserts if called. 
    virtual int GetEntityId() const;

    // Member functions

    geuVtxDescriptor* VtxDescriptor() const { return _vtx_descriptor; }
    void SetVtxDescriptor(geuVtxDescriptor* in) { _vtx_descriptor = in; }

    geuEdgeDescriptor* Edge1Descriptor() const { return _edge1_descriptor; }
    void SetEdge1Descriptor(geuEdgeDescriptor* in) { _edge1_descriptor = in; }

    geuEdgeDescriptor* Edge2Descriptor() const { return _edge2_descriptor; }
    void SetEdge2Descriptor(geuEdgeDescriptor* in) { _edge2_descriptor = in; }

    geuFaceDescriptor* FaceDescriptor() const { return _face_descriptor; }
    void SetFaceDescriptor(geuFaceDescriptor* in) { _face_descriptor = in; }

    /// checks in case of gsldot cstrted from face and edges if edges lie on face
    bool CheckEdgesContainedInFace(const ftrFeatureList*) const;

    bool Regenerate(const ftrFeatureList*);
    bool RegenerateFromVertex(const ftrFeatureList*);
    bool RegenerateFromIPVertexOntoEdge(const ftrFeatureList*);
    bool RegenerateFromIPEdgeCenter(const ftrFeatureList*);
    bool RegenerateFromIPEdgeMidpoint(const ftrFeatureList*);
    bool RegenerateFromFace(const ftrFeatureList*);
    bool RegenerateFromEdge(const ftrFeatureList*, double parm);

    /// returns a gdy_HitRecord*
    virtual void* CreateHitRecord(const ftrFeatureList*)const;
    const gmlVertexGI* GetVertex() const;
    const gmlVertexGI* FindVertex(const ftrFeatureList&);

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

private:

    // Initialize all members
    void InitializeClassMembers();

    geuVtxDescriptor* _vtx_descriptor;
    geuEdgeDescriptor* _edge1_descriptor;
    geuEdgeDescriptor* _edge2_descriptor;
    geuFaceDescriptor* _face_descriptor;

    const gmlVertexGI* _vp;
    bool         	_first_regen;

    double _param;
    double _d1;
    double _d2;

    clsxp1DArrayListUint _parent_ids; // To store parent ids

public:

    // Messaging/Database interface
    gmuDot(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};


#endif  // #ifdef gmuDot_h