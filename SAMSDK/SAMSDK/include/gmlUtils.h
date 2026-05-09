/* -*- mode: c++ -*- */
#ifndef gmlUtils_h
#define gmlUtils_h

// Begin local includes

#include <attAttrib.h>
#include <caxEnum.h>
#include <QString>
#include <cowListInt.h>
#include <cowMapInt2ArrayString.h>
#include <cowListString.h>
#include <caxMeshPropData.h>
#include <caxMeshPropUtils.h>
#include <caxElemGeomSense.h>
#include <caxStruct.h>
#include <clsxp1DArrayListDouble.h>
#include <clsxp1DArrayListInt.h>
#include <gmlCaxSymConst.h>
#include <gmlInstanceGC.h>
#include <gmlListComponent.h>
#include <gmlPersIdArray.h>
#include <omuVarrayInt.h>
#include <omuVarrayPtr.h>
#include <omiIntMultiMapInt.h>
#include <omiBlkBitVect.h>
#include <gslUtils.h>

class gmlGeometricComponent;
class gmlGeometricModel;
class gmlFaceGI;
class gmlVertexGI;
class gmlCoedgeGI;
class gmlCellGI;
class gmlToolGeometry;
class gmlCoedgeList;
class gslPlane;
class gslPoint;
class gslDot;
class clsReadVisitor;
class clsWriteVisitor;
class bmeMesh;

/////////////////////////////////////////////////////////////////
//                                                             //
//                 GENERAL TOPOLOGY TRAVERSAL UTILITIES        //
//                                                             //
/////////////////////////////////////////////////////////////////

// BEGIN CODE GRABBER BLOCK
////////////////////////////////////////
// UTILITIES FOR VERTEX INTERROGATIONS
////////////////////////////////////////

// test whether two vertices are at the same position in space
extern bool gmlAreVerticesAtSamePosition(const gmlVertexGI&, const gmlVertexGI&);


const gmlFaceGI* gmlFaceConnectingTwoVertices(const gmlVertexGI*, const gmlVertexGI*);


// test whether a given vertex bounds a given face.
extern bool gmlIsVertexInFace(const gmlFaceGI& face, const gmlVertexGI& vertex);

// test whether a given vertex bounds a given cell.
extern bool gmlIsVertexInCell(const gmlVertexGI& ver, const gmlCellGI& cell);


// Get all the isoplated vertices in a given face
extern const gmlVertexGI** gmlGetIsolatedVerticesInFace(const gmlFaceGI&, int& num_vertices);

extern int gmlValencyOfVertex(const gmlVertexGI* this_vx, const gmlCoedgeGI* coedge_out, const gmlCellGI* this_cell);  // Coedge flowing out of the vx

extern bool gmlIsVertexBoundsCoedge(const gmlVertexGI&, const gmlCoedgeGI&);

extern bool gmlIsVertexOnCurve(const gmlVertexGI&, const gmlCoedgeGI&);

////////////////////////////////////////
// UTILITIES FOR COEDGE INTERROGATIONS
////////////////////////////////////////

// get the tangent to a coedge at one of its vertices
extern gslVector* gmlGetTangent(const gmlCoedgeGI&, const gmlVertexGI&);

// find the coedge that is shared by two given vertices. Returns NULL if 
// failed to find one.
extern const gmlCoedgeGI* gmlGetConnectedCoedge(const gmlVertexGI&, const gmlVertexGI&);

// test whether all coedges of a given are on the same curve.
// Method returns true if they are.
extern bool gmlFaceCoedgesOnSameCurve(const gmlFaceGI*);

// Tests the connectivity of coedges to see
//    if they are branched
//    if they have any gaps
//    if they are forming a closed loop
// This method does not retun the coedges if they are not connected
// or have branches.
// The method returns an ordered set of connected edges optionally
// beginning from the start vertex passed in and if the start vertex
// is one of the two free vertices in case of an open chain.
// The returned chain is always arranged such that it is S-E|S-E|S-E
extern void gmlGetConnectedCoedges(
    const gmlListComponent&,
    gmlListComponent& oOrderedCoedges,
    bool& oEdgesBranched,
    bool& oEdgesHaveGaps,
    bool& oClosedLoop,
    int& oNumVertices,
    uint& oStartVtxId,
    uint& oEndVtxId,
    uint iFreeStartVtxId = -1);

extern bool
gmlVertexBoundedByEdges(uint iVtxId,
    const gmlListComponent& iCoedges);

// test whether two coedges are on the same curve and are correnected
// by coedges on that curve.
extern bool
gmlAreCoedgesConnectedOnComCurve(
    const gmlCoedgeGI& ce1,
    const gmlCoedgeGI& ce2);

extern double
gmlGetLengthConnectedComCurve(
    const gmlCoedgeGI& ce1,
    const gmlCoedgeGI& ce2);

// Reorder the array of coedges into a connected form
extern const gmlCoedgeGI**
gmlReOrderCoedges(
    const gmlCoedgeGI**,
    const int);

// test whether all the edges that bound the face have a straight geometry
extern bool
gmlAllEdgesStraight(const gmlFaceGI&);

extern const gmlCoedgeGI**
gmlGetCoedgesAroundVertex(const gmlVertexGI*, int&);

extern const gmlFaceGI**
gmlGetFacesAroundEdge(const gmlCoedgeGI*, int&);

extern const gmlFaceGI**
gmlGetFacesAroundEdges(const gmlListComponent&, int&);

extern bool
gmlFaceBoundedByCoedgesOrPartners(const gmlFaceGI*, const gmlListComponent&);


// return true if the coedge represent circle or a spline that
// has a circular geometry
extern bool
gmlIsApproxCircular(const gmlCoedgeGI*,
    const double tol,
    gslPoint& center,
    gslVector& normal,
    double& rad);

////////////////////////////////////////
// UTILITIES FOR FACE INTERROGATIONS
////////////////////////////////////////

// Get the vertices of a given Face.
extern const gmlVertexGI**
gmlGetFaceVertices(const gmlFaceGI*, int&);

extern int
gmlNoVerticesInFace(const gmlFaceGI& face);

//     Given a coedge return a partner coedge that lies on the same face loop.
//     Usually NULL is returned, unless the coedge is a scratch or a bridge coedge
extern const gmlCoedgeGI*
gmlPartnerCoedgeOnFace(const gmlCoedgeGI*);


// return true if the edges share a face
extern bool
gmlEdgesShareFace(const gmlCoedgeGI* ce1,
    const gmlCoedgeGI* ce2);


//  Return True if the edge that points to the given coedge  bound the given face
extern bool
gmlEdgeBoundFace(
    const gmlCoedgeGI* this_ce,
    const gmlFaceGI* this_face);

// Get the coedges of a given Face.
extern const gmlCoedgeGI**
gmlGetFaceCoedges(const gmlFaceGI*, int&);

// Get the coedges of a given Face.
extern const gmlCoedgeGI**
gmlGetFaceCoedgesAndPartners(const gmlFaceGI*, int&);

// get the number of coedges in face
extern int
gmlGetNumCoedgesInFace(const gmlFaceGI*);

// Get the Edge of a given Face. Only one coedge for each edge
// is returned. 
extern const gmlCoedgeGI**
gmlGetFaceEdges(const gmlFaceGI*, int&);


// get a coedge of the given face that is bounded by the given vertex
extern const gmlCoedgeGI*
gmlGetCoedgeAtVertex(const gmlFaceGI* this_face,
    const gmlVertexGI* this_vertex);

// Returns TRUE if there is a cell on either side of the face
extern bool
gmlFaceDoubleSided(const gmlFaceGI*);


//  Method tests whether a given face is in 2D space. To be in 2D space 
//  the face must be planar. In this case it is enough to one point on the face
//  and normal
extern bool
gmlIsFaceIn2DSpace(const gmlFaceGI& face);


// Get a normal to a face at a given point
extern void
gmlGetNormalToFace(
    const gmlFaceGI&,
    const gslPoint&,
    gslVector&);


// get the inward normal to a face at a given point on a given coedge.
extern void
gmlGetInwardNormalToFace(
    const gmlFaceGI&,
    const gmlCoedgeGI&,
    const gslPoint&,
    gslVector&);


extern const gmlFaceGI**
gmlGetConnectedFaces(const gmlFaceGI*, int&, bool share_vertices = false);

extern void
gmlGetConnectedFaces(const gmlFaceGI*, omiBlkBitVect& conn_faces, bool share_vertices = false);

extern void gmlGetConnectedFaces(const gmlFaceGI*, double min_face_angle, omiBlkBitVect& conn_faces);

extern void gmlGetConnectedFaces(const gmlFaceGI* this_face, bool external, bool internal,
    double curvDeviation,
    omiBlkBitVect& conn_faces);

////////////////////////////////////////
// UTILITIES FOR CELL INTERROGATIONS
////////////////////////////////////////


// Returns TRUE if the given cell is in FRONT of this face
extern bool
gmlFrontCell(const gmlFaceGI*, const gmlCellGI*);

// Returns TRUE if the given cell is at the BACK of this face
extern bool
gmlBackCell(const gmlFaceGI*, const gmlCellGI*);


// Get the vertices of the given cell
extern const gmlVertexGI**
gmlGetCellVertices(const gmlCellGI*, int&);


// get the edges that bound the given cell. Only one coedge for each
// edge is returned
extern const gmlCoedgeGI**
gmlGetCellEdges(const gmlCellGI*, int&);


// Get all coedges bounding the cell
extern const gmlCoedgeGI**
gmlGetCellCoedges(const gmlCellGI*, int&);


extern int
gmlGetNumCoedgesInCell(const gmlCellGI*);


// get the number of faces in a given cell
extern int
gmlGetNumOfFacesInCell(const gmlCellGI& this_cell);

extern int
gmlGetNumOfFacesInCell(const gmlCellGI*);

// get all faces of cel
extern const gmlFaceGI**
gmlGetCellFaces(
    const gmlCellGI* this_cell,
    int& nf);

extern void
gmlGetCellFaces(const gmlCellGI* this_cell, gmlListComponent& list);

extern bool
gmlCoedgeBoundsCell(const gmlCoedgeGI*, const gmlCellGI*);


////////////////////////////////////////
// UTILITIES FOR GM
////////////////////////////////////////

//     Get the set of geometric components that locally have the highest 
//     dimension
extern const gmlGeometricComponent**
gmlGetHighestDimGCs(const gmlGeometricModel& this_gm,
    uint& num_gcs,
    bool include_ref_rep = false);
void
gmlGetHighestDimGCs(const gmlGeometricModel& this_gm,
    gmlListComponent& gcs,
    bool include_ref_rep = false);

// Get all max-dim GCs that touch any GCs in the given list.
gmlListInstanceGC
gmlGetTouchingMaxDimRegions(const gmlListInstanceGC& gcs);


extern void
gmlGetHierarchicalComps(const gmlGeometricComponent* this_gc,
    gmlListComponent& hierarchical_comps);


extern bool
gmlGCNeedsSidedness(const gmlGeometricComponent* gc);

extern bool
gmlSameTopology(const gmlGeometricModel* gm1,
    const gmlGeometricModel* gm2);



/// a primitive version of checking. Should compare topology before calling
/// this function.
/// finds if the sum of areas of all faces is the same
/// also finds if sum of length of wire edges is the same
extern bool
gmlSameGeometry(const gmlGeometricModel* gm,
    const gmlToolGeometry* toolGm);

////////////////////////////////////////
// UTILITIES FOR SOLID INTERROGATIONS
////////////////////////////////////////


const gmlCellGI**
gmlGetSolidCells(
    const gmlGeometricModel& this_solid,
    int& ncells);



////////////////////////////////////////
// UTILITIES FOR WIREFRAME INTERROGATIONS
////////////////////////////////////////




////////////////////////////////////////
// UTILITIES FOR GC INTERROGATIONS
////////////////////////////////////////



// Get the vertices of a given Geometric Component.
extern const gmlVertexGI**
gmlGetGCVertices(const gmlGeometricComponent*, int&);



// Get all the unique GMs that contain a set of GeometricComponets
// The caller is responsible for deallocating the array memory
extern const gmlGeometricModel**
gmlGetUniqueGMs(const gmlGeometricComponent** gcs,
    const int num_gc,
    int& num_gm);

//
//     Get all the gcs (cells or domain edges)  that a share an edge (or a face) 
//     with this cell.
//
extern const gmlGeometricComponent**
gmlGetNgbrGCsShareEdge(
    const gmlGeometricComponent* this_gc,    // given gc
    int& num_ngbr_gcs);                     // return no. of gcs



//      Test whether the two given points coincide.  The tolerance is based
//      on the size of the given gmodel.
bool
gmlPointPointCoincide(
    const gslPoint& p1,
    const gslPoint& p2,
    const gmlGeometricModel* gmodel);

bool
gmlPointPointCoincide(
    const gslDot& p1,
    const gslDot& p2,
    const gmlGeometricModel* gmodel);


bool
gmlPointPointCoincide(
    const gslDot& p1,
    const gslDot& p2,
    const gmlGeometricComponent** gcs,
    const int num_gc);


// two functions that compute the properties of the circum-circle
// that pass through 3-points
bool
gmlGetCircumRadius(const gslPoint& pt1,
    const gslPoint& pt2,
    const gslPoint& pt3,
    double& radius);

bool
gmlGetCircumCircleData(const gslPoint& pt1,
    const gslPoint& pt2,
    const gslPoint& pt3,
    double& radius,
    gslPoint& center,
    gslVector& axis);


////////////////////////////////////////
// UTILITIES FOR GM INTERROGATIONS
////////////////////////////////////////


// Get the coedges of a given GM
extern const gmlCoedgeGI**
gmlGetGMCoedges(const gmlGeometricModel&, int& num_ce,
    bool include_ref_body = true);


// get all faces in a GM
extern const gmlFaceGI**
gmlGetGMFaces(
    const gmlGeometricModel* gm,
    int& nf);


///////////////////////////////////////////
// SOME FUNCTIONS TO QUERY ORIGINAL_GC
///////////////////////////////////////////


// Test whether the two geometric components share a common original
// geometric component
extern bool
gmlSameOriginalGC(
    const gmlGeometricComponent* gc1,
    const gmlGeometricComponent* gc2);

// Get the cells of a solid model that its original gc points to the 
// original_cell or to the same original_gc as original_cell points to
extern const gmlCellGI**
gmlGetNewCellsFromOriginalCell(
    const gmlGeometricModel* sld,
    const gmlCellGI* original_cell,
    int&);

// Get a cell of a solid model that its original gc points to the 
// original_cell or to the same original_gc as original_cell points to
extern const gmlCellGI*
gmlGetNewCellFromOriginalCell(
    const gmlGeometricModel* gm,
    const gmlCellGI* original_cell);


// get all vertices for which the original gc is NULL
extern const gmlVertexGI**
gmlGetNewVertices(
    const gmlGeometricModel* gm,
    uint& num_verts);

////////////////////////////////////////
// UTILITIES FOR GEOMETRIC TESTS
////////////////////////////////////////

//
// WARNING: The following three methods ASSUME that unit_dir is indeed a unit
//          vector.
// project a point on a straight line defined by a point & vector
extern void
gmlProjectPointOntoStrLine(const gslVector& unit_dir,
    const gslPoint& pt_on_line,
    const gslPoint& pt,
    gslPoint& projected_pt);

// Find the distance of point to a straight line defined by a point & vector
extern double
gmlGetDistanceToStrLine(const gslVector& unit_dir,
    const gslPoint& pt_on_line,
    const gslPoint& pt);

// Compute the material angle (in radians) at a given vertex.
const gmlCoedgeGI*
gmlGetCoedgeOnFace(const gmlCoedgeGI& ce,
    const gmlFaceGI& face);

extern bool
gmlGetMaterialAngle(
    const gmlCoedgeGI& coedge1,
    const gmlCoedgeGI& coedge2,
    const gmlFaceGI& face,
    double& angle);

extern double
gmlGetMaterialAngle(
    const gmlVertexGI& this_vx,     // vertex to be tested.
    const gmlCoedgeGI& coedge_out,  // Coedge flowing out of vx
    const gmlFaceGI& face);

extern double
gmlGetMaterialAngle(
    const gmlVertexGI& this_vx,     // vertex to be tested.
    const gmlCoedgeGI& coedge_out,  // Coedge flowing out of vx
    const gmlCoedgeGI& coedge_in,  // Coedge flowing into the vx
    const gmlFaceGI& face);

extern double
gmlGetMaterialAngleInParamSpace(
    const gmlVertexGI& this_vx,     // vertex to be tested.
    const gmlCoedgeGI& coedge_out,  // Coedge flowing out of vx
    const gmlFaceGI& face);

bool
gmlGetSmallestMaterialAngle(const gmlCoedgeGI* ce1,
    const gmlCoedgeGI* ce2,
    double& angle);
// Compute the angle (in radians) between a coedge and a line.
// The line is defined as vector with a given direction.
// Note that, the method may return any one of the two
// angles between the coedge and specified line.
extern double
gmlGetAngle(
    const gmlVertexGI& this_vertex,
    const gmlCoedgeGI& coedge,
    const gmlFaceGI& face,
    gslVector& line_dir);


// Compute the angle (in radians) between a coedge and a line.
// The line is defined as vector with a given direction.
// Note that, the method may return any one of the two
// angles between the coedge and specified line.
//
// This method differs from a previous one because the point
// where the angle is measured is not a vertex but an internal to point
// to the coedge. 
extern double
gmlGetAngle(
    const gslPoint& this_pos,
    const gmlCoedgeGI& coedge,
    const gmlFaceGI& face,
    gslVector& line_dir);

/// Find if the given edges form a closed loop 
bool gmlIsValidLoop(const gmlListInstanceGC& in_coedges,
    bool& has_tolerant);

bool gmlGetNumLoops(const gmlListInstanceGC& in_coedges, int& num_loops);


///< Function to compare two caxbodies and if equivalent copy a persid from original to new.

bool gmlMatchBodies(caxBODY& orig_body, caxBODY& new_body, int& num_faces_not_matched, int& num_edges_not_matched);



///////////////////////////////////////////////////////
// SOME SUPPORTING FUNCTIONS FOR TRANSIENT MESH ATTRIBUTES
//////////////////////////////////////////////////////
// Traverse the list of attributes of the given entity
// and return the attribute that matches the type we are 
// looking for, this may be NULL.

extern attAttrib* gmlFindAttrib(const gmlGeometricComponent*, attAttribType);


// Deep copy the attributes from one entity to another.

extern
void gmlCopyAttribsFromTo(const gmlGeometricComponent*,  // Original GC
    const gmlGeometricComponent*   // Copy GC
);
extern
void gmlCopyAttribsFromTo(const gmlGeometricComponent*,
    const gmlGeometricComponent*,
    attAttribType
);

extern
void gmlCopyAttribsTo(const gmlGeometricComponent*  // Child GC
);

extern void
gmlCopyGeomAcceptAttribTo(const gmlGeometricComponent* to_gc);

extern
void gmlCopyAttribsFromTo(const gmlGeometricModel*,  // Original GM
    const gmlGeometricModel*   // Copy GM
);


// Delete all attributes attached to the entity

extern
void gmlDeleteAttribs(const gmlGeometricComponent*);


extern
void gmlGetSplitGCs(const gmlGeometricComponent*,
    int*,                            // Num children returned
    const gmlGeometricComponent***);  // Array of children returned


extern
void
WritePersIdVector(const clsWriteVisitor& pers_id_wv, const clsUid& pers_id_uid,
    const clsWriteVisitor& feature_id_wv, const clsUid& feature_id_uid,
    const clsWriteVisitor& body_id_wv, const clsUid& body_id_uid,
    const gmlPersIdArray& parr);

extern
gmlPersIdArray
ReadPersIdVector(const clsReadVisitor& pers_id_rv,
    clsUid* pers_id_uid,
    const clsReadVisitor& feature_id_rv,
    clsUid* feature_id_uid,
    const clsReadVisitor& body_id_rv,
    clsUid* body_id_uid);
extern
gmlPersIdArray
ReadPersIdVector(const clsReadVisitor& pers_id_rv,
    clsUid* pers_id_uid,
    const clsReadVisitor& feature_id_rv,
    clsUid* feature_id_uid);

inline caxPersId gmlmakePersId(int pid, int fid, int bid) {
    caxPersId p = { pid, fid, bid };
    return p;
};


#define GML_READ_PERS_ID_I( VISITOR, MEMBER ) \
      gmlmakePersId( \
	  CLS_READ_PRIM_I( VISITOR, int, MEMBER ## _pers_id ),   \
	  CLS_READ_PRIM_I( VISITOR, int, MEMBER ## _feature_id ), \
	   CLS_READ_PRIM_I( VISITOR, int, MEMBER ## _body_id ))   \

#define GML_WRITE_PERS_ID_I( VISITOR, MEMBER )                \
    int MEMBER ## _pers_id = MEMBER.pers_id;                  \
    int MEMBER ## _feature_id = MEMBER.feature_id;            \
    int MEMBER ## _body_id = MEMBER.body_id;                  \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _pers_id );          \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _feature_id );       \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _body_id )

#define GML_ATTR_PERS_ID_I( MEMBER )             \
     CLS_ATTR_INT_I( MEMBER ## _pers_id )        \
    .CLS_ATTR_INT_I( MEMBER ## _feature_id )     \
    .CLS_ATTR_INT_I( MEMBER ## _body_id )

#define GML_READ_PERS_ID_ARRAY_I(VISITOR,MEMBER,PERSUID,FEATUREUID,BODYUID)     \
    ReadPersIdVector(                                                   \
        CLS_READ_OBJ_I(VISITOR, MEMBER ## _pers_id), PERSUID,           \
        CLS_READ_OBJ_I(VISITOR, MEMBER ## _feature_id), FEATUREUID,     \
        CLS_READ_OBJ_I(VISITOR, MEMBER ## _body_id), BODYUID)           \

#define GML_WRITE_PERS_ID_ARRAY_I(VISITOR,MEMBER,PERSUID,FEATUREUID,BODYUID)    \
    WritePersIdVector(                                                  \
        clsWriteVisitor(VISITOR, clsFieldHandle(#MEMBER "_pers_id", e_ ## MEMBER ## _pers_id)), PERSUID, \
        clsWriteVisitor(VISITOR, clsFieldHandle(#MEMBER "_feature_id", e_ ## MEMBER ## _feature_id)), FEATUREUID, \
        clsWriteVisitor(VISITOR, clsFieldHandle(#MEMBER "_body_id", e_ ## MEMBER ## _body_id)), BODYUID, \
        MEMBER)
#define GML_WRITE_PERS_ID_ARRAY_I_OBJECT(VISITOR,MEMBER,OBJECT,PERSUID,FEATUREUID,BODYUID)    \
    WritePersIdVector(                                                  \
        clsWriteVisitor(VISITOR, clsFieldHandle(#MEMBER "_pers_id", e_ ## MEMBER ## _pers_id)), PERSUID, \
        clsWriteVisitor(VISITOR, clsFieldHandle(#MEMBER "_feature_id", e_ ## MEMBER ## _feature_id)), FEATUREUID, \
        clsWriteVisitor(VISITOR, clsFieldHandle(#MEMBER "_body_id", e_ ## MEMBER ## _body_id)), BODYUID, \
        OBJECT)

#define GML_ATTR_PersIdArray_I(MEMBER)                          \
    CLS_ATTR_xp1DArrayListInt_I( MEMBER ## _pers_id )           \
   .CLS_ATTR_xp1DArrayListInt_I( MEMBER ## _feature_id )        \
   .CLS_ATTR_xp1DArrayListInt_I( MEMBER ## _body_id )

#define GML_ENUM_PERS_ID( MEMBER ) \
    e_ ## MEMBER ## _pers_id,      \
    e_ ## MEMBER ## _feature_id,    \
    e_ ## MEMBER ## _body_id


//////////////////////////////////////////////////////////////
// Utilitties for DDB persistence support for caxSeedControls
//////////////////////////////////////////////////////////////

extern clsxp1DArrayListDouble gmlmakeClsDoubleArrayFromCax(
    const caxDoubleArray& caxArray,
    const clsUid& caxArrayUid
);

#define GML_READ_DOUBLE_ARRAY_I( VISITOR, MEMBER ) \
    CLS_READ_OBJ_I( VISITOR, MEMBER ## _values )

#define GML_WRITE_DOUBLE_ARRAY_I( VISITOR, MEMBER, ARRAY, UID )         \
    clsxp1DArrayListDouble MEMBER ## _values = gmlmakeClsDoubleArrayFromCax( ARRAY, UID ); \
    CLS_WRITE_OBJ_I( VISITOR, MEMBER ## _values, MEMBER ## _values )

#define GML_ATTR_DOUBLE_ARRAY_I( MEMBER ) \
    CLS_ATTR_xp1DArrayListDouble_I( MEMBER ## _values )

#define GML_ENUM_DOUBLE_ARRAY( MEMBER ) \
    e_ ## MEMBER ## _values


extern caxSeedControls gmlmakeSeedControls(
    caxSeedStatus seedStatus,
    caxSeedType seedType,
    caxSeedCreator seedCreator,
    caxSeedBiasMethod seedBiasMethod,
    int numElems,
    double maxElemSize,
    double lfRatio,
    double maxRelativeSag,
    double minElemSizeFactor,
    double firstElemSize,
    double lastElemSize,
    bool seedStatus_asis,
    bool seedType_asis,
    bool seedCreator_asis,
    bool seedBiasMethod_asis,
    bool numElems_asis,
    bool maxElemSize_asis,
    bool lfRatio_asis,
    bool maxRelativeSag_asis,
    bool minElemSizeFactor_asis,
    bool firstElemSize_asis,
    bool lastElemSize_asis,
    const clsxp1DArrayListDouble& explPosns
);


////////////////////////////////////////////////////////////////
// Utilitties for DDB persistence support for caxElemCtrlParams
////////////////////////////////////////////////////////////////

extern caxElemCtrlParams gmlmakeElemCtrlParams(
    const QString& elemType,
    caxGeomOrder geomOrder,
    caxElemLibrary elemLibrary,
    bool hrGlsStiffnessDefined,
    bool bendingHrGlsDefined,
    bool drillingHrGlsDefined,
    double hrGlsStiffness,
    double bendingHrGls,
    double drillingHrGls,
    caxKinematicSplit kinematicSplit,
    caxHourglassControl hourglassCtrl,
    double weightFactor,
    caxStressRate stressRate,
    bool displHrGlsDefined,
    bool rotHrGlsDefined,
    bool oopDispHrGlsDefined,
    double displHrGls,
    double rotHrGls,
    double oopDispHrGls,
    caxSoAccuracy soAccuracy,
    caxDistortionControl distortionCtrl,
    bool lengthRatioDefined,
    double lengthRatio,
    bool   maxDegradationDefined,
    bool   viscosityDefined,
    double maxDegradation,
    double viscosity,
    caxElemDeletion elemDeletion,
    bool linearBulkViskDefined,
    bool quadraticBulkViskDefined,
    double linearBulkVisk,
    double quadraticBulkVisk
);

#define GML_READ_ELEM_CTRL_PARAMS_I( VISITOR, MEMBER ) \
    gmlmakeElemCtrlParams( \
        CLS_READ_PRIM_I( VISITOR, QString, MEMBER ## _elemType ), \
        caxGeomOrder( gmlGeomOrderConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _geomOrder ) ) ), \
        caxElemLibrary( gmlElemLibraryConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _elemLibrary ) ) ), \
        CLS_READ_PRIM_I( VISITOR, bool, MEMBER ## _hrGlsStiffnessDefined ), \
        CLS_READ_PRIM_I( VISITOR, bool, MEMBER ## _bendingHrGlsDefined ), \
        CLS_READ_PRIM_I( VISITOR, bool, MEMBER ## _drillingHrGlsDefined ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _hrGlsStiffness ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _bendingHrGls ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _drillingHrGls ), \
        caxKinematicSplit( gmlKinematicSplitConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _kinematicSplit ) ) ), \
        caxHourglassControl( gmlHourglassControlConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _hourglassCtrl ) ) ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _weightFactor ), \
        caxStressRate( gmlStressRateConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _stressRate ) ) ), \
        CLS_READ_PRIM_I( VISITOR, bool, MEMBER ## _displHrGlsDefined ), \
        CLS_READ_PRIM_I( VISITOR, bool, MEMBER ## _rotHrGlsDefined ), \
        CLS_READ_PRIM_I( VISITOR, bool, MEMBER ## _oopDispHrGlsDefined ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _displHrGls ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _rotHrGls ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _oopDispHrGls ), \
        caxSoAccuracy( gmlSoAccuracyConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _soAccuracy ) ) ), \
        caxDistortionControl( gmlDistortionControlConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _distortionCtrl ) ) ), \
        CLS_READ_PRIM_I( VISITOR, bool, MEMBER ## _lengthRatioDefined ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _lengthRatio ), \
        CLS_READ_PRIM_I( VISITOR, bool, MEMBER ## _maxDegradationDefined ), \
        CLS_READ_PRIM_I( VISITOR, bool, MEMBER ## _viscosityDefined ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _maxDegradation ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _viscosity ), \
        caxElemDeletion( gmlElemDeletionConst( CLS_READ_ENUM_I(VISITOR, MEMBER ## _elemDeletion ) ) ), \
        CLS_READ_PRIM_I( VISITOR, bool, MEMBER ## _linearBulkViskDefined ), \
        CLS_READ_PRIM_I( VISITOR, bool, MEMBER ## _quadraticBulkViskDefined ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _linearBulkVisk ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _quadraticBulkVisk ))


#define GML_WRITE_ELEM_CTRL_PARAMS_I( VISITOR, MEMBER ) \
    QString MEMBER ## _elemType = MEMBER.GetElemType(); \
    caxGeomOrder MEMBER ## _geomOrder = MEMBER.GetGeomOrder(); \
    caxElemLibrary MEMBER ## _elemLibrary = MEMBER.GetElemLibrary(); \
    bool MEMBER ## _hrGlsStiffnessDefined = MEMBER.HrGlsStiffnessDefined(); \
    bool MEMBER ## _bendingHrGlsDefined = MEMBER.BendingHrGlsDefined(); \
    bool MEMBER ## _drillingHrGlsDefined = MEMBER.DrillingHrGlsDefined(); \
    double MEMBER ## _hrGlsStiffness = MEMBER.GetHrGlsStiffness(); \
    double MEMBER ## _bendingHrGls = MEMBER.GetBendingHrGls(); \
    double MEMBER ## _drillingHrGls = MEMBER.GetDrillingHrGls(); \
    caxKinematicSplit MEMBER ## _kinematicSplit = MEMBER.GetKinematicSplit(); \
    caxHourglassControl MEMBER ## _hourglassCtrl = MEMBER.GetHourglassCtrl(); \
    double MEMBER ## _weightFactor = MEMBER.GetWeightFactor(); \
    caxStressRate MEMBER ## _stressRate = MEMBER.GetStressRate(); \
    bool MEMBER ## _displHrGlsDefined = MEMBER.DisplHrGlsDefined(); \
    bool MEMBER ## _rotHrGlsDefined = MEMBER.RotHrGlsDefined(); \
    bool MEMBER ## _oopDispHrGlsDefined = MEMBER.OOPDispHrGlsDefined(); \
    double MEMBER ## _displHrGls = MEMBER.GetDisplHrGls(); \
    double MEMBER ## _rotHrGls = MEMBER.GetRotHrGls(); \
    double MEMBER ## _oopDispHrGls = MEMBER.GetOOPDispHrGls(); \
    caxSoAccuracy MEMBER ## _soAccuracy = MEMBER.GetSoAccuracy(); \
    caxDistortionControl MEMBER ## _distortionCtrl = MEMBER.GetDistortionCtrl(); \
    bool MEMBER ## _lengthRatioDefined = MEMBER.LengthRatioDefined(); \
    double MEMBER ## _lengthRatio = MEMBER.GetLengthRatio(); \
    bool MEMBER ## _maxDegradationDefined = MEMBER.MaxDegradationDefined(); \
    bool MEMBER ## _viscosityDefined = MEMBER.ViscosityDefined(); \
    double MEMBER ## _maxDegradation = MEMBER.GetMaxDegradation(); \
    double MEMBER ## _viscosity = MEMBER.GetViscosity(); \
    caxElemDeletion MEMBER ## _elemDeletion = MEMBER.GetElemDeletion(); \
    bool MEMBER ## _linearBulkViskDefined = MEMBER.LinearBulkViskDefined(); \
    bool MEMBER ## _quadraticBulkViskDefined = MEMBER.QuadraticBulkViskDefined(); \
    double MEMBER ## _linearBulkVisk = MEMBER.GetLinearBulkVisk(); \
    double MEMBER ## _quadraticBulkVisk = MEMBER.GetQuadraticBulkVisk(); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _elemType ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _geomOrder, gmlGeomOrderConst ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _elemLibrary, gmlElemLibraryConst ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _hrGlsStiffnessDefined ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _bendingHrGlsDefined ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _drillingHrGlsDefined ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _hrGlsStiffness ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _bendingHrGls ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _drillingHrGls ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _kinematicSplit, gmlKinematicSplitConst ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _hourglassCtrl, gmlHourglassControlConst ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _weightFactor ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _stressRate, gmlStressRateConst ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _displHrGlsDefined ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _rotHrGlsDefined ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _oopDispHrGlsDefined ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _displHrGls ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _rotHrGls ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _oopDispHrGls ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _soAccuracy, gmlSoAccuracyConst ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _distortionCtrl, gmlDistortionControlConst ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _lengthRatioDefined ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _lengthRatio ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _maxDegradationDefined ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _viscosityDefined ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _maxDegradation ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _viscosity ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _elemDeletion, gmlElemDeletionConst ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _linearBulkViskDefined ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _quadraticBulkViskDefined ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _linearBulkVisk ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _quadraticBulkVisk );


#define GML_ATTR_ELEM_CTRL_PARAMS_I( MEMBER ) \
     CLS_ATTR_STRING_I( MEMBER ## _elemType ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _geomOrder ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _elemLibrary ) \
    .CLS_ATTR_BOOL_I( MEMBER ## _hrGlsStiffnessDefined ) \
    .CLS_ATTR_BOOL_I( MEMBER ## _bendingHrGlsDefined ) \
    .CLS_ATTR_BOOL_I( MEMBER ## _drillingHrGlsDefined ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _hrGlsStiffness ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _bendingHrGls ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _drillingHrGls ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _kinematicSplit ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _hourglassCtrl ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _weightFactor ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _stressRate ) \
    .CLS_ATTR_BOOL_I( MEMBER ## _displHrGlsDefined ) \
    .CLS_ATTR_BOOL_I( MEMBER ## _rotHrGlsDefined ) \
    .CLS_ATTR_BOOL_I( MEMBER ## _oopDispHrGlsDefined ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _displHrGls ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _rotHrGls ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _oopDispHrGls ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _soAccuracy ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _distortionCtrl ) \
    .CLS_ATTR_BOOL_I( MEMBER ## _lengthRatioDefined ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _lengthRatio ) \
    .CLS_ATTR_BOOL_I( MEMBER ## _maxDegradationDefined ) \
    .CLS_ATTR_BOOL_I( MEMBER ## _viscosityDefined ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _maxDegradation ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _viscosity ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _elemDeletion) \
    .CLS_ATTR_BOOL_I( MEMBER ## _linearBulkViskDefined ) \
    .CLS_ATTR_BOOL_I( MEMBER ## _quadraticBulkViskDefined ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _linearBulkVisk ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _quadraticBulkVisk )




#define GML_ENUM_ELEM_CTRL_PARAMS( MEMBER ) \
    e_ ## MEMBER ## _elemType, \
    e_ ## MEMBER ## _geomOrder, \
    e_ ## MEMBER ## _elemLibrary, \
    e_ ## MEMBER ## _hrGlsStiffnessDefined, \
    e_ ## MEMBER ## _bendingHrGlsDefined, \
    e_ ## MEMBER ## _drillingHrGlsDefined, \
    e_ ## MEMBER ## _hrGlsStiffness, \
    e_ ## MEMBER ## _bendingHrGls, \
    e_ ## MEMBER ## _drillingHrGls, \
    e_ ## MEMBER ## _kinematicSplit, \
    e_ ## MEMBER ## _hourglassCtrl, \
    e_ ## MEMBER ## _weightFactor, \
    e_ ## MEMBER ## _stressRate, \
    e_ ## MEMBER ## _displHrGlsDefined, \
    e_ ## MEMBER ## _rotHrGlsDefined, \
    e_ ## MEMBER ## _oopDispHrGlsDefined, \
    e_ ## MEMBER ## _displHrGls, \
    e_ ## MEMBER ## _rotHrGls, \
    e_ ## MEMBER ## _oopDispHrGls, \
    e_ ## MEMBER ## _soAccuracy, \
    e_ ## MEMBER ## _distortionCtrl, \
    e_ ## MEMBER ## _lengthRatioDefined, \
    e_ ## MEMBER ## _lengthRatio, \
    e_ ## MEMBER ## _maxDegradationDefined, \
    e_ ## MEMBER ## _viscosityDefined, \
    e_ ## MEMBER ## _maxDegradation, \
    e_ ## MEMBER ## _viscosity, \
    e_ ## MEMBER ## _elemDeletion, \
    e_ ## MEMBER ## _linearBulkViskDefined, \
    e_ ## MEMBER ## _quadraticBulkViskDefined, \
    e_ ## MEMBER ## _linearBulkVisk, \
    e_ ## MEMBER ## _quadraticBulkVisk


//////////////////////////////////////////////////////////////
// Utilitties for DDB persistence support for caxMeshControls
//////////////////////////////////////////////////////////////

extern caxMeshControls gmlmakeMeshControls(
    caxMeshTopology meshTopology,
    caxMeshTechnique meshTechnique,
    caxMeshAlgorithm meshAlgorithm,
    caxMeshTransition meshTransition,
    caxAllowStructAlg allowStruct,
    double growthRatio
);

#define GML_READ_MESH_CONTROLS_I( VISITOR, MEMBER ) \
    gmlmakeMeshControls( \
        caxMeshTopology( gmlMeshTopologyConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _meshTopology ) ) ), \
        caxMeshTechnique( gmlMeshTechniqueConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _meshTechnique ) ) ), \
        caxMeshAlgorithm( gmlMeshAlgorithmConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _meshAlgorithm ) ) ), \
        caxMeshTransition( gmlMeshTransitionConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _meshTransition ) ) ), \
        caxAllowStructAlg( gmlAllowStructAlgConst( CLS_READ_ENUM_I( VISITOR, MEMBER ## _allowStructAlg ) ) ), \
        CLS_READ_PRIM_I( VISITOR, double, MEMBER ## _growthRatio ))

#define GML_WRITE_MESH_CONTROLS_I( VISITOR, MEMBER ) \
    caxMeshTopology MEMBER ## _meshTopology = MEMBER.GetMeshTopology(); \
    caxMeshTechnique MEMBER ## _meshTechnique = MEMBER.GetMeshTechnique(); \
    caxMeshAlgorithm MEMBER ## _meshAlgorithm = MEMBER.GetMeshAlgorithm(); \
    caxMeshTransition MEMBER ## _meshTransition = MEMBER.GetMeshTransition(); \
    double MEMBER ## _growthRatio = MEMBER.GetGrowthRatio(); \
    caxAllowStructAlg MEMBER ## _allowStructAlg = MEMBER.GetAllowStructAlg(); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _meshTopology, gmlMeshTopologyConst ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _meshTechnique, gmlMeshTechniqueConst ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _meshAlgorithm, gmlMeshAlgorithmConst ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _meshTransition, gmlMeshTransitionConst ); \
    CLS_WRITE_ENUM_I( VISITOR, MEMBER ## _allowStructAlg, gmlAllowStructAlgConst ); \
    CLS_WRITE_PRIM_I( VISITOR, MEMBER ## _growthRatio ); 

#define GML_ATTR_MESH_CONTROLS_I( MEMBER ) \
     CLS_ATTR_ENUM_I( MEMBER ## _meshTopology ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _meshTechnique ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _meshAlgorithm ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _meshTransition ) \
    .CLS_ATTR_ENUM_I( MEMBER ## _allowStructAlg ) \
    .CLS_ATTR_DOUBLE_I( MEMBER ## _growthRatio ) 

#define GML_ENUM_MESH_CONTROLS( MEMBER ) \
    e_ ## MEMBER ## _meshTopology, \
    e_ ## MEMBER ## _meshTechnique, \
    e_ ## MEMBER ## _meshAlgorithm, \
    e_ ## MEMBER ## _meshTransition, \
    e_ ## MEMBER ## _growthRatio, \
    e_ ## MEMBER ## _allowStructAlg



/////////////////////////////////////////////////////
//
// SOME SUPPORTING FUNCTIONS FOR MESH PROPERTIES 
//
/////////////////////////////////////////////////////
//
// 
//
//

extern void
gmlDeleteElemTypeProp(const gmlGeometricComponent* gc, uint layerId = 0);

extern bool
gmlGcHasEdgeSeedProp(const gmlGeometricComponent* prop_carrier);

extern void
gmlResetSeedStatus(const gmlListInstanceGC&, caxSeedStatus);

extern bool
gmlGcHasPartSeedProp(const gmlGeometricModel*);

extern caxSeedControls
gmlGetPartSeedControls(const gmlGeometricModel*);

extern caxSeedControls
gmlGetSeedControlData(const gmlGeometricComponent* prop_carrier);

extern bool
gmlGcHasAMapRegionProp(const gmlGeometricComponent* prop_carrier);

extern const gmlVertexGI**
gmlGetMapRgnCorners(const gmlGeometricComponent* prop_carrier, int& num_corners);

extern caxMeshControls
gmlGetMeshControlData(const gmlGeometricComponent* prop_carrier);

// The 'layerId' refers to a reinforcement ID, if applicable.
extern caxElemControls
gmlGetElementTypeData(const gmlGeometricComponent* gc, uint layerId = 0);


extern caxGeomOrder
gmlGetMeshOrderData(const gmlGeometricComponent* prop_carrier);

extern bool
gmlGcHasASweepPathProp(const gmlGeometricComponent* prop_carrier);

extern const gmlCoedgeGI*
gmlGetSweepPathFromProp(const gmlGeometricComponent* prop_carrier, bool&);


extern void
gmlCopyPropFromTo(const gmlGeometricComponent* from_carrier,
    const gmlGeometricComponent* to_carrier,
    caxPropertyKind);

extern bool
gmlGCHasElemGeomSenseProp(const gmlGeometricComponent* prop_carrier);


extern caxElemGeomSense
gmlGetElemGeomSenseData(const gmlGeometricComponent* prop_carrier);


// return true if they have the same sense
extern bool
gmlGetElemGeomSense(const gmlGeometricComponent* prop_carrier);


// Return true if a seam crack
extern bool
gmlGCIsSeamCrack(const gmlGeometricComponent* prop_carrier);


// Traverse the given model and mark on the given bit vector the IDs of all 
// mesh property features that are referenced by any GCs.
void
gmlGetReferencedMeshPropFeats(const gmlGeometricModel* gm,
    omiBlkBitVect& featureIds);

extern bool
gmlGcHasGeomThicknessProp(const gmlGeometricComponent* prop_carrier);

extern bool
gmlGetGeomThicknessData(const gmlGeometricComponent* prop_carrier,
    caxThicknessAssignMethod& thickness_method,
    caxThicknessCreator& thickness_creator,
    double& thickness,
    gmlListComponent& top_faces,
    gmlListComponent& bottom_faces);

////////////////////////////////////////////////////////
//
// 

extern bool
gmlHasVirtTopoAttrib(const gmlGeometricComponent*, int& feat_id);

// Adopt a transition state where attribute and feat
// id remain intact, but clear the soft/child flag.
extern void
gmlDisableVirtualTopoAttrib(const gmlGeometricComponent*);

extern void
gmlDeleteVirtualTopoAttrib(const gmlGeometricComponent*);

extern void
gmlDisableVirtualTopoAttribs(const gmlListComponent&);


extern bool
gmlIsSoftVirtTopo(const gmlGeometricComponent*);

extern bool
gmlIsSoftVirtTopo(const gmlGeometricComponent*, int& feat_id);

extern void
gmlRecoverSoftVirtComps(const gmlGeometricModel*, int feat_id, gmlListComponent& soft_comps);

extern bool
gmlGetChildFeatIds(const gmlListComponent*, cowListInt&);

extern bool
gmlIsChildVirtTopo(const gmlGeometricComponent*);

extern bool
gmlIsChildVirtTopo(const gmlGeometricComponent*, int& feat_id);

// Returns the virtual parent of a child gc
extern const gmlGeometricComponent*
gmlGetChildsBackPointer(const gmlGeometricComponent*);

extern void
gmlDeleteVirtualTopoAttribs(const gmlListComponent&);

extern void
gmlVirtTopoFtrListOwner(const gmlGeometricComponent*,
    bool test_bndr,
    bool& on_parent,
    bool& on_child);

/////////////////////////////////////////////////////////

void
gmlGetElemCtrlParams(caxENTITY* pEnt, caxElemCtrlParams* pCaxElemCtrlparams,
    int ElemCtrltype, uint layerId = 0);



/////////////////////////////////////
//
//       SET RELATED FUNCTIONS
//
/////////////////////////////////////


void gmlInstallSidedSet(gmlListComponent& comp, // list of ptrs to gml entities
    uint feature_id, // set feature id
    omuVarrayInt& flips,
    caxMigrationType how_to_split,
    caxMigrationType how_to_merge,
    cowMapInt2ArrayString reinfNames = cowMapInt2ArrayString());

void gmlInstallSet(gmlListComponent& comp, // list of ptrs to gml 
                          //  entities
    uint feature_id, // set feature id
    caxMigrationType how_to_split,
    caxMigrationType how_to_merge);

bool
gmlHasCarriers(const gmlGeometricModel* model,
    const omuVarrayInt& ids,
    bool original = FALSE);

void gmlRetrieveCarriers(const gmlGeometricModel* handle,
    const omuVarrayInt& ids,
    gmlListComponent& comps,
    bool original = FALSE,
    bool search_cells = true,
    bool search_faces = true,
    bool search_coedges = true,
    bool search_vertices = true);

void gmlRetrieveSidedCarriers(const gmlGeometricModel* handle,
    const omuVarrayInt& ids,
    gmlListComponent& comps,
    omuVarrayInt& flips,
    cowMapInt2ArrayString& reinfs,
    bool original = FALSE,
    bool search_cells = true,
    bool search_faces = true,
    bool search_coedges = true,
    bool search_vertices = true);


bool
gmlSetSurfCommonToAll(const gmlListComponent& components,
    omuVarrayInt& uncommon_prt_set_ids,
    omuVarrayInt& uncommon_prt_surf_ids,
    omuVarrayInt& uncommon_pi_set_ids,
    omuVarrayInt& uncommon_pi_surf_ids
);

void
gmlRemoveSetSurfIfNotCommonToAll(const gmlListComponent& components);

const gmlGeometricComponent*
gmlGetMatchingComponent(const gmlListComponent& list,
    const gslPoint& point,
    int lastGCId = 0,  // Guess this GC for performance
    bool is_ignored_gc = false);

const gmlGeometricComponent*
gmlGetMatchingComponent(const gmlListComponent& list,
    const gslPoint& point,
    const gmlGeometricComponent* gc, // Guess this GC for performance
    bool is_ignored_gc = false);


///
// Gets all the coedges on which the given point lies. This routine returns
// coedges in/on which point lies. (caxCONTAINMENT_IN and caxCONTAINMENT_ON)
//
// model   - in  - Geometric model.
// point   - in  - Point to be used.
// vCompIn - out - List of coedges with containment in.
// vCompOn - out - List of coedges with containment on.
//
void gmlGetMatchingCoedges(const gmlGeometricModel& model,
    const gslPoint& point,
    gmlListComponent& vCompIn,
    gmlListComponent& vCompOn);

void gmlGetMatchingSoftCoedges(const gmlGeometricModel& model,
    const gslPoint& point,
    gmlListComponent& vCompIn,
    gmlListComponent& vCompOn);

/// deletes all unused acis memory and returns it back to the OS
void gmlFreeAcisMemory();

/// Checks if face normals are aligned and if not returns a list of faces 
/// which have to have their normals flipped
void gmlAreFacesAligned(const gmlListComponent& face_list,
    omuVarrayInt& flips);

//create a bmeMesh from all the external faces combined

bmeMesh* gmlGetSurfaceMesh(const gmlGeometricModel* gm);

// create a mesh on a single edge
bmeMesh* gmlGetMesh(const gmlCoedgeGI* ce, int granularity = gsl_Coarse);

// create a mesh on a single face
bmeMesh* gmlGetMesh(const gmlFaceGI* face);

void gmlClearAllColorAttributes(gmlGeometricModel* gm);

void  gmlSetColorAttribute(
    const gmlGeometricModel* gm,
    int* rgb_index, ///< 3 indices, each from 0 to 255, if NULL, will clear attrib
    gmlListComponent& glist);

int  gmlGetEntitiesByColorAttribute(
    const gmlGeometricModel* gm,
    int* rgb_index, ///< 3 indices, each from 0 to 255
    gmlListComponent& glist,
    bool cleanUp ///< remove color attrib after finding entity
);

bool gmlIsPlanarTool(const gmlToolGeometry* tool_gm,
    gslPoint& root,
    gslVector& normal);

bool
gmlBoxIntersectPlan(const gslBBox& box,
    const gslPoint& root,
    const gslVector& normal);

void
gmlGetCoedgeBBoxParamSpace(const gmlFaceGI& face,
    const gmlCoedgeGI& ce,
    double& u_min,
    double& u_max,
    double& v_min,
    double& v_max);

bool
gmlGetLoopBBoxParamSpace(const gmlFaceGI& face,
    const uint loop_index,
    double& u_min,
    double& u_max,
    double& v_min,
    double& v_max);

bool
gmlMapRgnCornersValid(const gmlGeometricComponent* prop_carrier);

bool
gmlMapRgnCornersValid(const gmlGeometricComponent* gc,
    const gmlVertexGI** corners,
    const int num_corners);

void
gmlCreateBoolMarkNonMeshable(gmlToolGeometry* tg);

void
gmlCreateBoolMarkAttachmentPt(gmlToolGeometry* tg);

void
gmlCreateBoolMarkAttachmentLine(gmlToolGeometry* tg);

bool
gmlHasNonMeshableBoolMark(const gmlGeometricComponent* gc);

bool
gmlIsAttachment(const gmlGeometricComponent* gc);

bool
gmlIsAttachmentPt(const gmlGeometricComponent* gc);

bool
gmlIsAttachmentLine(const gmlGeometricComponent* gc);

void gmlCreateBoolMarkReference(caxBODY& body);
bool gmlIsReference(const caxBODY& body);
bool gmlIsReference(const gmlGeometricComponent* gc);


bool gmlHasOnlyAttachments(const caxBODY& body);

QString
gmlGetColor(const gmlGeometricModel& gm);


bool
gmlGetFourFaceCorners(const gmlFaceGI& face,
    const gmlVertexGI*** corners_ppp,
    const double ang_tol_cnvx);

bool
gmlGetLoopSidesFromCorners(const gmlCoedgeGI* start_ce,
    const omiBlkBitVect& corner_ids,
    const int num_corners,
    gmlCoedgeList** sides);

bool
gmlGetFaceCnvxCorners(const gmlFaceGI& face,
    omiBlkBitVect& corner_ids,
    int& num_corners,
    const int max_num_cnvx_corners,
    const double ang_tol_cnvx_deg,
    const double ang_tol_cncv_deg,
    const double ang_tol_sharp_deg);

bool
gmlGetLoopCnvxCorners(const gmlFaceGI& face,
    const uint loop_index,
    omiBlkBitVect& corner_ids,
    int& num_corners,
    const int max_num_cnvx_corners,
    const double ang_tol_cnvx_deg,
    const double ang_tol_cncv_deg,
    const double ang_tol_sharp_deg);

//
// Methods to compute aspect ratio
//

bool
gmlGetAspectRatio(const gmlFaceGI* face,
    double& aspect_ratio);

bool
gmlGetAspectRatio(const gmlFaceGI* face,
    double& aspect_ratio,
    int& num_sides,
    gmlCoedgeList** sides,
    bool& closed,
    bool& side_0_long);

void
gmlGetAspectRatioFourSided(const gmlCoedgeList** sides,
    double& aspect_ratio,
    bool& side_0_long);

void
gmlGetAspectRatioFourSidedClosedOneLoop(const gmlCoedgeList** sides,
    double& aspect_ratio,
    bool& side_0_long);

void
gmlGetAspectRatioFourSidedClosedTwoLoops(const gmlCoedgeList** sides,
    double& aspect_ratio,
    bool& side_0_long);

void
gmlGetAspectRatioTwoSidedOneLoop(const gmlFaceGI* face,
    const gmlCoedgeList** sides,
    double& aspect_ratio,
    bool& side_0_long);

void
gmlGetAspectRatioTriTopo(const gmlCoedgeList** sides,
    double& aspect_ratio);

//
//  Methods the get the sides of a face
//

bool
gmlGetFaceSidesClosedOneLoop(const gmlFaceGI* face,
    gmlCoedgeList** sides);

bool
gmlGetAspectRatioFourSidedOpen(const gmlFaceGI* face,
    double& aspect_ratio,
    gmlCoedgeList** sides,
    bool& side_0_long);

bool
gmlGetAspectRatioFourSidedClosedOneLoop(const gmlFaceGI* face,
    double& aspect_ratio,
    gmlCoedgeList** sides,
    bool& side_0_long);

bool
gmlGetAspectRatioFourSidedClosedTwoLoops(const gmlFaceGI* face,
    double& aspect_ratio,
    gmlCoedgeList** sides,
    bool& side_0_long);

bool
gmlVerifyRectFaceTopology(const gmlFaceGI& face,
    bool allow_closed_planar,
    bool& closed,
    bool& has_seam);

bool
gmlVerifyFaceTopologyOneLoop(const gmlFaceGI& face,
    const uint min_num_edges,
    bool allow_closed_planar,
    bool& closed);

bool
gmlVerifyRectFaceTopologyTwoLoops(const gmlFaceGI& face,
    bool allow_closed_planar,
    bool& closed);

bool
gmlGetMinAngleBetweenFaces(const gmlCoedgeGI& ce1,
    const gmlCoedgeGI& ce2,
    double& min_angle);


//
// Get the 3 or 4 sides of a blend face
//

bool
gmlGetBlendSides(const gmlFaceGI* face,
    gmlCoedgeList** sides,
    int& num_sides,
    bool& closed,
    bool& has_seam);

bool
gmlGetBlendSidesOneLoop(const gmlFaceGI* face,
    gmlCoedgeList** sides,
    int& num_sides,
    bool& closed);

bool
gmlGetBlendSidesOneLoop(const gmlFaceGI* face,
    gmlCoedgeList** sides,
    int& num_sides,
    bool& closed);

bool
gmlIsValidBlendTopoOneLoop(const gmlFaceGI* face,
    bool& closed);

bool
gmlGetBlendSidesOneLoopClosed(const gmlFaceGI* face,
    gmlCoedgeList** sides);

bool
gmlGetBlendSidesOneLoopOpen(const gmlFaceGI* face,
    gmlCoedgeList** sides,
    int& num_sides);


bool
gmlGetBlendSidesMultiLoops(const gmlFaceGI* face,
    gmlCoedgeList** sides,
    int& num_sides,
    bool& closed,
    bool& has_seam);

bool
gmlGetCircumCircle(const gslPoint& pt1,
    const gslPoint& pt2,
    const gslPoint& pt3,
    gslPoint& center,
    double& radius);


// Apply a simple test to check whether a 4-sided face belong to a close surface. Here a close
// surface is a when the neigboring faces on two opposite sides are the same.
bool
gmlFaceSubsetOfClosedSurface(const gmlFaceGI* face,
    const gmlCoedgeList** sides,
    const int num_sides);

bool
gmlGetBlendData(const gmlFaceGI* face,
    const gslPoint& pt,
    bool use_pt,
    double& radius,
    double& subtend_angle);

double
gmlGetSideApproxRadius(const gmlCoedgeList* side);

double
gmlGetSideApproxSubtendAngle(const gmlCoedgeList* side);


bool
gmlGetBlendSubtendAngle(const gmlFaceGI* face,
    double& subtend_angle);

bool
gmlGetBlendSubtendAngle(const gmlFaceGI* face,
    gmlCoedgeList** sides,
    int num_sides,
    bool closed,
    bool has_seam,
    double& subtend_angle);

double
gmlGetSubtendAngle(const gmlFaceGI* face,
    const gmlCoedgeList* side1,
    const gmlCoedgeList* side2);

double
gmlGetSubtendAngle(const gmlFaceGI* face,
    const gslPoint& pt1,
    const gmlCoedgeList* opp_side);

bool
gmlGetBlendRadius(const gmlFaceGI* face,
    const gslPoint& pt,
    bool use_pt,
    double& radius);


bool
gmlGetCornerAngle(const gmlVertexGI* vrt,
    const gmlCoedgeGI* ce,
    const gmlFaceGI* face,
    double& angle);

bool
gmlGetCornerAngle(const gmlCoedgeGI* edge,
    double& smallest_angle,
    int& num_mat_angles);

bool
gmlGetCornerAngle(const gmlVertexGI* vrt,
    double& smallest_angle,
    int& num_mat_angles);

double
gmlGetApproxShortestEdge(const gmlFaceGI* face);

bool
gmlSameCurvatureSense(const gmlCoedgeGI* ce1,
    const gmlCoedgeGI* ce2,
    bool& sense);

extern void gmlAttachFacetsGMFaces(gmlGeometricModel* gm);
extern void gmlRemoveFacetsGMFaces(gmlGeometricModel* gm);

double
gmlGetMaxFaceThickness(const gmlFaceGI* face,
    const gmlCoedgeList* side1,
    const gmlCoedgeList* side2);


// Get the sides of 2, 3, or 4-sided faces
bool
gmlGetFaceSides234(const gmlFaceGI* face,
    gmlCoedgeList** sides,
    int& num_sides,
    bool& closed,
    bool& has_seam);

bool
gmlGetFaceSidesFourSidedOpen(const gmlFaceGI* face,
    gmlCoedgeList** sides);

bool
gmlGetFaceSidesFourSidedClosedTwoLoops(const gmlFaceGI* face,
    gmlCoedgeList** sides);


bool
gmlCheckStairness(const gmlFaceGI* face,
    const gmlCoedgeList** sides,
    int num_sides,
    bool closed,
    const double dihedral_angle_tol,
    double& height,
    int& stair_dir);

bool
gmlFaceSidesRepresentStairFtr(const gmlFaceGI* face,
    const gmlCoedgeList* side1,
    const gmlCoedgeList* side2,
    const double dihedral_angle_tol);

bool
gmlGetSideMaterialAngleCnvxCncv(const gmlCoedgeList* side,
    double dihedral_angle_tol,
    bool& is_cnvx,
    bool& is_cncv);

double
gmlGetApproxRadiusBtwnSides(const gmlFaceGI* face,
    const gmlCoedgeList* side1,
    const gmlCoedgeList* side2);

bool
gmlDistanceBetween2Ents(const gmlGeometricComponent* ents1,
    const gmlGeometricComponent* ents2,
    double& minDist, gslPoint& clstPt1, gslPoint& clstPt2);

bool
gmlDistanceBetweenFaces(const gmlListComponent& ents1, const gmlListComponent& ents2,
    double* minDist, double* maxDist, double* avgDist);

caxENTITY_LIST
gmlConvertToEntityList(const gmlListInstanceGC& gcs);

void
gmlCreateGeomThicknessProp(const int feature_id,
    const gmlListInstanceGC& target_faces,
    const caxThicknessCreator thickness_creator,
    const gmlListInstanceGC& top_faces,
    const gmlListInstanceGC& bottom_faces);

void
gmlCreateGeomThicknessProp(const int feature_id,
    const gmlListInstanceGC& target_faces,
    const caxThicknessCreator thickness_creator,
    const double thickness);

void
gmlCountEntitiesFromCaxBodies(const gmlGeometricModel* gm,
    int& num_vertices, int& num_coedges,
    int& num_faces, int& num_cells);

void gmlRemoveIsolatedVerticesInBody(const gmlGeometricModel* iGm);

// END CODE GRABBER BLOCK
#endif  // #ifdef gmlUtils_h
