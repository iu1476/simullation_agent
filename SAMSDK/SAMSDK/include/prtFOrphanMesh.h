/* -*- mode: c++ -*- */
#ifndef prtFOrphanMesh_h
#define prtFOrphanMesh_h

//
// Includes
//

//
// Begin local includes
//

#include <bmeTypes.h>
#include <cowListInt.h>
#include <ftrAccessor.h>
#include <gslPoint.h>
/*todo
#include <idb_Utils.h>
*/
#include <prtFFeature.h>
#include <typTypeTag.h>
#include <clsUid.h>

//
// Forward Declaration
//
class aioostream;
class bmeElementClass;
class bmeMesh;
class bmeNodeData;
class ftrFeatureList;
class gslMatrix;
class gslPlane;
class gslPoinr;
class utiCoordCont3D;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Base class definition
//

class prtFOrphanMesh : public prtFFeature
{
public:

    // Constructors, Destructor

    //    From an ODB 
    prtFOrphanMesh(uint pagenum, ftrFeatureList* flist,
        uint mesh_part_id,
        bmeMesh* mesh);

    //    A 2d from a 3d (cutting plane)
    prtFOrphanMesh(uint pagenum,
        ftrFeatureList* flist2d,
        const bmeMesh* mesh3D,
        const gslPoint& origin,
        const gslPoint& pointA,
        const gslPoint& pointB,
        uint            mesh_part_id,
        cowListInt** nodeChildren,
        cowListInt** elemChildren);

    //    A 3d from a 2d (extrusion)
    prtFOrphanMesh(uint pagenum,
        ftrFeatureList* flist2d,
        const bmeMesh* mesh3D,
        uint           numLayers,
        double           elSize,
        uint           mesh_part_id);

    //    Mirror about a plane
    prtFOrphanMesh(uint pagenum,
        ftrFeatureList* flistNew,
        const bmeMesh* meshOld,
        const gslPlane& plane,
        uint           mesh_part_id,
        int* nodeMap);

    prtFOrphanMesh(
        uint pagenum,
        ftrFeatureList* fl,
        uint part_id,
        uint numNodes,
        const cowListInt& nodeLabelArray,
        utiCoordCont3D& coord,
        uint numClasses,
        bmeElementClass** classes);

    prtFOrphanMesh(const prtFOrphanMesh&);
    virtual ~prtFOrphanMesh();
    virtual void Suppress(bool user_supp = true);
    virtual void Resume();

    /////////////////////////////
    // Copy
    virtual ftrFeature* Copy() const;

    // Member functions

        /// scale, then mirror about plane
    bool ScaleAndMirror(double scale,
        gslPlane plane,
        bool doMirror);

    bool Regenerate(ftrFeatureList*);
    bool OK() const;       			// is feature sanity OK?

    virtual void UpdateTimeStamps();
    virtual bool IsDetachable() const;

    //    uint GetMeshPartID() const;

    void Print(aioostream&) const;                // print details
    void SpecInfo(aioostream&) const;             // Info

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    prtFOrphanMesh* DeepCopy() const
    {
        return (prtFOrphanMesh*)(this->ftrFeature::DeepCopy());
    }

protected:

private:

    void GenerateNodeElementLabels();

    struct EdgeData
    {
        int node1;
        int node2;
        int nodeNumber;
        int nearNode;
        bool isDefined;
        bool isIntersected;
    };

    bmeMesh* _mesh;
    uint     _mesh_part_id;
    bool       _ok;

    uint     maxHashed;
    uint     dbleHashFactor;
    uint     numIntersectedEdges;

    void InitEdgeData(EdgeData* edgeList);

    uint CheckEdgeList(EdgeData* edgeList,
        uint     node1,
        uint     node2);
    void SetEdgeData(uint currKey,
        EdgeData* edgeList,
        uint* nodeFlag,
        const bmeNodeData& nodeData,
        const gslPlane& cuttingPlane,
        const gslMatrix& transform,
        gslArrayPoint& newNodePoints,
        cowListInt** nodeChildren);

    void CreateCenterNode(uint numIntersectedNodes,
        int* tempConn,
        gslArrayPoint& newNodePoints);

    void ComputeAreaAndCenter(const gslPoint& p1,
        const gslPoint& p2,
        const gslPoint& p3,
        double& area,
        double& x,
        double& y);
    int TraverseFace(int kFace,
        int kEdge,
        int kStartEdge,
        uint* markFaces,
        uint* markEdges,
        EdgeData* edgeList,
        uint* edgeConn,
        uint* nodeFlag,
        const bmeNodeData& nodeData,
        const gslPlane& cuttingPlane);

    void CorrectNormals(int numElements,
        int** connectFixed,
        gslArrayPoint& newNodePoints);

    bool Collapsed(int* connect);

public:

    // Messaging/Database interface
    prtFOrphanMesh(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


typedef ftrAccessor<prtFOrphanMesh> prtFOrphanMeshAC;

#endif  // #ifdef prtFOrphanMesh_h