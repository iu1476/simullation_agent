#ifndef brpBody_h
#define brpBody_h

// Begin local includes

#include <caxEnum.h>
#include <brpHitRecord.h>
#include <cowListInt.h>
#include <g3dSphere.h>
#include <g3dXForm.h>
#include <gslMatrix.h>
#include <gslBBox.h>
#include <gslPoint.h>
#include <omuTableInt.h>
#include <omuTablePtr.h>
#include <omuVarrayInt.h>
#include <omuVarrayPtr.h>

// Pull in GeometricModel and friends.

class gmlGeometricModel;
class gmlInterestingPoint;
class omiBlkBitVect;
struct caxIntArray;
struct caxDisplayMesh;

class bmgFacetStrips;
class bmeMesh;

struct brpIsolineData
{
    cowListInt numPoints;
    gslArrayPoint points;
};

class brpBody
{

public:
    ////////////////////////////////////////////////
    // Constructor, destructor
    //
    // Constructor to create a Body from a GM,
    // and an access method to get to the GM.
    brpBody(
        const gmlGeometricModel*,
        const gslMatrix& t,
        uint pagenum
    );
    virtual ~brpBody();

    // Get GM
    const gmlGeometricModel* GetGM(void) const { return gm; }

    // Set GM
    void SetGM(const gmlGeometricModel* _gm);

    ////////////////////////////////////////////////
    // Type of Body: Solid, Shell, Wire
    enum BType { Solid, Shell, Wire, Vertex, None };
    BType BodyType(void) const { return body_type; }

    ////////////////////////////////////////////////
    // Access to identifiers.
    uint GetPID(void) const { return pid; }

    ////////////////////////////////////////////////
    // Access to extent and transform info.
    const gslBBox& BBox(void) const { return _bbox; }
    const g3dXForm& XForm(void) const { return xform; }
    const gslMatrix& GslXForm(void) const { return gslxform; }
    void SetTransform(const gslMatrix&);

    ////////////////////////////////////////////////
    // Access to topology.
    // A brpBody has:
    //                0..1     refPoints
    //                0..(V-1) vertices
    //                0..(E-1) edges
    //                0..(F-1) faces
    //                0..(C-1) cells
    virtual uint GetNumRefPoints(void) const;

    // pass in edgeVect to get vertices attached to those edges
    virtual void GetVertexIds(omiBlkBitVect& out,
        const omiBlkBitVect* edgeVect = 0,
        const omiBlkBitVect* faceVect = 0) const;

    // Return E
    virtual void GetEdgeIds(omiBlkBitVect& out,
        caxGMType type = cax_INVALID) const;

    // Return F
    virtual void GetFaceIds(omiBlkBitVect& out,
        caxGMType type = cax_INVALID) const;

    virtual void GetCellIds(omiBlkBitVect& out) const;


    // Generic function for gml Comp types
    virtual void GetCompIds(omiBlkBitVect& out,
        brpHitRecord::brpCType,
        caxGMType type = cax_INVALID,
        bool is_ignored_gc = false) const;

    virtual void GetSoftEdgeIds(omiBlkBitVect& out,
        caxGMType type = cax_INVALID) const;

    virtual void GetSoftVertexIds(omiBlkBitVect& out) const;

    ////////////////////////////////////////////////
    // Inverse lookup functions

    uint GetEdgeId(int) const;  // from coedge id to edge id
    uint GetCoedgeId(int) const;  // from edge id to coedge id

    ////////////////////////////////////////////////
    // Feature id access functions
    // The GetXXXFeatureId() methods return the feature id of the
    // owning feature of the given component (0 if no feature id found).
    // The GetFeatureXXX methods return the ids of all the components
    // that belong to the given feature.
    virtual int GetEdgeFeatureId(uint edge_id) const;
    virtual void GetFeatureEdges(int feat_id, omuVarrayInt* out,
        caxGMType type = cax_INVALID) const;
    virtual int GetFaceFeatureId(uint edge_id) const;
    virtual void GetFeatureFaces(int feat_id, omuVarrayInt* out) const;
    virtual int GetVertexFeatureId(uint vert_id) const;
    virtual void GetFeatureVertices(int feat_id, omuVarrayInt* out) const;

    ////////////////////////////////////////////////
    // Access to display polylines and polygons.

    virtual bool GetVertexCoords(uint vertex_id,
        float* coords) const;

    virtual void GetSoftVertexCoords(uint vertex_id,
        float* coords) const;

    /// returns a pointer to display data - do not delete edge_nodes 
    /// after calling this function
    caxDisplayMesh* GetEdgePolylines(uint edge_id,
        caxIntArray* edge_nodes) const;

    /// returns a pointer to display data - do not delete edge_nodes 
    /// after calling this function
    caxDisplayMesh* GetSoftEdgePolylines(uint edge_id,
        caxIntArray* edge_nodes) const;

    // The returned polygons can only be triangles---new rules.
    caxDisplayMesh* GetFacePolygons(uint face_id) const;
    brpIsolineData* GetFaceIsolines(uint face_id) const;


    ////////////////////////////////////////////////
      // Interesting Point info, used by IP editor
    uint NumIPs() const;
    const gmlInterestingPoint* GetIP(uint ip_num) const;

    ////////////////////////////////////////////////
    // Access to geometry types.
    // These are the types that are used in picking.
    // For geometry data access, use a derived class of brpBody.

    enum CurveType 
    {
        Straight = 2000,
        OtherCurve
    };

    virtual CurveType EdgeCurveType(uint edge_id) const;

    enum SurfaceType 
    {
        Plane = 3000,
        Cone,
        OtherSurface
    };

    virtual SurfaceType FaceSurfaceType(uint face_id) const;

    bmgFacetStrips* GetFacetStrips(int faceId);
    bmeMesh* GetBmeMesh(int faceId);

private:
    brpBody(const brpBody&) { assert(0); }

    void StoreTopologyBitVectors();

private:
    void ConstructExtent(void);

    BType body_type; // 8, 2
    uint pid; // 12, 3

    const gmlGeometricModel* gm; // 16, 2

    // store in 2 formats 
    gslMatrix gslxform; // 24
    g3dXForm xform; // 160

    gslBBox _bbox; // 224
    int context_; // 320, 80 Module in which constructed
    int instance_; // 324, 81

    omuTablePtr isolines_; // 328 face id, isoline brpIsolineData

    const omiBlkBitVect* wireEdgeIds; // 360, 45 
    const omiBlkBitVect* shellEdgeIds; // 368, 46
    const omiBlkBitVect* solidEdgeIds; // 376, 47

    const omiBlkBitVect* shellFaceIds; // 384, 48
    const omiBlkBitVect* solidFaceIds; // 392, 49

    const omiBlkBitVect* vertexIds; // 400, 50
    const omiBlkBitVect* cellIds; // 408, 51
};

#endif /* brpBody_h */