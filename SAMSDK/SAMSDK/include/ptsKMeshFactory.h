/* -*- mode: c++ -*- */
#ifndef ptsKMeshFactory_h
#define ptsKMeshFactory_h

// Begin Local Includes.


//
// Includes
//

//
// Begin local includes
//


#include <caxEnum.h>
#include <bmeTypes.h>
#include <QString>
#include <cowMapInt2Int.h>

#include <rgnCSetDataList.h>
/* todo
#include <dtuDatum.h>
#include <dtuDatumContainer.h>
*/
#include <gmlIFace.h>
#include <omuVarrayInt.h>
#include <ptsKSymConst.h>
#include <ptoKPartRepository.h>
#include <skeTypes.h>
#include <gdyTypes.h>


//
// Forward declarations
//

class basNewModel;
class bmeMesh;
class bmeElementClass;
class brpImportHolder;
class dtmFPlane;
class dtuDatum;
class dtuDatumAxis;
class dtuDatumPlane;
class dtuDatumPoint;
class ftrFeatureList;
class ftrPrimaryObject;
class gmlCoedgeGI;
class gmlInterestingPoint;
class gmlVertexGI;
class gmuPlane;
class gslDot;
class gslPlane;
class gslPoint;
class gslStLine;
class gslVector;
class odiKModel;
class omuArguments;
class prtFDot;
class ptoKPart;
class rgnCSetData;
class skcSketch;

class utiCoordCont3D;
class rgnCSubsetData;
class odiKModel;
class odiKPart;
class odiKMesh;
class shpShape;
class shpArsDataHolder;
//
// Class definition
//
/**
 *  Create orphan meshes from various input
 *  Add them to a new part's feature list
 *  All methods are static
 */

class ptsKMeshFactory
{

public:
    ///     Create a Deformable, rigid, or Analytic part from an odb.
    static int FromOdb(
        ptoKPart& part,
        ftrFeatureList* flist,
        const odiKModel* model,
        basNewModel& bModel,
        const QString& modelName,
        const QString& importSet,
        const QString& importInstance,
        ptsKShapeConst importShape,
        int step,
        int frame,
        bool throwExecptOnPrtErr = true);

    static int FromOdb(ptoKPart& part,
        const odiKPart& odbPart,
        ftrFeatureList* flist,
        const odiKModel* model,
        basNewModel& bModel,
        const QString& modelName,
        ptsKShapeConst importShape,
        int step,
        int frame);

    ///     Create an orphan mesh part by importing elements and nodes from an odb.
    ///     The node coordinates may be in the deformed or undeformed configuration.
    ///     Sets and surfaces will be recreated from the ODB data
    static int MeshPartFromOdb(const odiKModel* model,
        ptoKPart& part,
        ftrFeatureList* flist,
        basNewModel& bModel,
        const QString& importSet,
        const QString& importInstance,
        ptsKShapeConst importShape,
        int step,
        int frame);
    static int MeshPartFromOdb(const odiKModel* model,
        ptoKPart& part,
        const odiKPart& odbPart,
        ftrFeatureList* flist,
        basNewModel& bModel,
        ptsKShapeConst importShape,
        int step,
        int frame);
    static int MeshPartFromOdb(const odiKModel* model,
        ptoKPart& odbPart,
        const odiKMesh& odiMesh,
        ftrFeatureList* flist,
        basNewModel& bModel,
        const QString& importSet,
        const QString& importInstance,
        ptsKShapeConst importShape,
        int step,
        int frame);

    /// Create a 2d orphan mesh part from a 3d orphan mesh part
    ///  by cutting the 3d part with a plane.
    ///
    static int SectionFrom3D(
        ptoKPart& part2d,
        const ptoKPart& part3d,
        const gslPoint& origin,
        const gslPoint& pointA,
        const gslPoint& pointB);

    /// Create a 3d orphan mesh part from a 2d orphan mesh part
    /// by extruding it in the +Z direction
    static int ExtrudeFrom2D(
        ptoKPart& part3d,
        const ptoKPart& part2d,
        double extLength,
        double elSize);

    /// Create an orphan mesh from ABAQUS/Batch input file.
    static int FromInputFile(
        ptoKPart& part,
        uint numNodes,
        const cowListInt& nodeLabelArray,
        utiCoordCont3D& coord,
        uint numClasses,
        bmeElementClass** classes);

    /// Create an orphan mesh feature from an existing orphan mesh
    /// by mirroring about a plane.
    static int Mirror(
        ptoKPart& partNew,
        const ptoKPart& partOld,
        const gslPlane& plane);

    /// Create a perimeter sketch from an existing 2D orphan mesh part
    /// and creates a 2d geometric part from the sketch. Sets are mapped.
    ///
    static int ProfileFrom2D(
        ptoKPart& part2dNew,
        const ptoKPart& part2dOld,
        skcSketch* newSketch,
        basNewModel& model,
        bool saveSketch,
        double angleTol, ///< a vertex is created on edge if angle is more than tol
        double splineCurvLim);

    /// Create a mesh from an ODB

    static bmeMesh* MeshFromOdb(
        const odiKModel* model,
        int instId,
        const QString& importSet,
        const QString& importInstance,
        ptsKShapeConst importShape,
        int step,
        int frame,
        int*& nodeFlag,
        int*& elementFlag,
        bool& axiSym,
        bool& rigid,
        int& numSpatialDim);
    static bmeMesh* MeshFromOdb(
        const odiKModel* model,
        int instId,
        const odiKMesh& odiMesh,
        const QString& importSet,
        const QString& importInstance,
        ptsKShapeConst importShape,
        int step,
        int frame,
        int*& nodeFlag,
        int*& elementFlag,
        bool& axiSym,
        bool& rigid,
        int& numSpatialDim);

    /// Get sets from both part and assembly where appropriate
    static void SetsFromOdb(
        const odiKModel* model,
        ftrPrimaryObject* part,
        basNewModel& bModel,
        const cowMapInt2Int& instIds,
        const rgnCSetDataList& setList,
        int numNodes = 0,
        const int* nodeFlag = 0,
        int numElements = 0,
        const int* elementFlag = 0);

    // To import an ODB at the assembly level, we copy *all* of the model mesh,
    // not just a portion.  In this assy-level case, the nodeFlag/elementFlag
    // may be omitted (indicating that they are not to be used). In this case,
    // the node/element mappings are assumed to be identical 1:1, i.e.:
    //             newNodeId = oldNodeId  
    static void CreateRegionsFromOdb(const odiKModel* model,
        const rgnCSetData& odiSet,
        ftrPrimaryObject* part,
        basNewModel& bModel,
        const cowMapInt2Int& instIds,
        int numNodes = 0,
        const int* nodeFlag = 0,     // node map
        int numElements = 0,
        const int* elementFlag = 0); // element map);

/// Generic routine to read datums from odb. Can be used
/// for part or assembly level datums.
/// 
/* todo
static void DatumsFromOdb(ftrFeatureList*, const dtuDatumContainer&);
*/

    static int AnalyticSurfaceFromOdb(const QString& modelName,
        const odiKModel* model,
        ptoKPart& part,
        const int odbMeshIndex,
        ftrFeatureList* flist);

    static int AnalyticSurface(ptoKPart& part,
        const shpArsDataHolder& data,
        skcSketch* sketch,
        const odiKPart& odiPart);


private:

    static gdySurfType ConvertSubsetToGdySurface(const rgnCSubsetData& ss,
        int surfaceSide,
        const shpShape* shape,
        bool& is_edge);


    /// Apply deformations to node coords
    static bool ApplyDeformation(const odiKModel* model,
        int instanceIndex,
        utiCoordCont3D& coord,
        int step,
        int frame,
        int numNodes,
        const int* nodeFlag);

    /// Generate the filters and node/elem mappings that will map the
    /// portion of the mesh to be copied to the original mesh.
    static void GenerateMeshFiltersAndMaps(const odiKModel* model,
        const QString& importSet,
        const QString& importInstance,
        int& numUserNodes,
        int*& nodeFlag,
        int& numUserElements,
        int*& elementFlag,
        int& numActiveClasses,
        int*& activeClasses,
        bool& axiSym,
        bool& rigid,
        int& numSpatialDim,
        bool& mixedRigidAndDeformable);
    static void GenerateMeshFiltersAndMaps(const odiKModel* model,
        const odiKMesh& odiMesh,
        const QString& importSet,
        const QString& importInstance,
        int& numUserNodes,
        int*& nodeFlag,
        int& numUserElements,
        int*& elementFlag,
        int& numActiveClasses,
        int*& activeClasses,
        bool& axiSym,
        bool& rigid,
        int& numSpatialDim,
        bool& mixedRigidAndDeformable);

    ///  Extracts the sets & surfaces from the model and creates regions in feature list
    ///  Called by SetsFromOdb
    static void Sets(
        const odiKModel* model,
        ftrPrimaryObject* part,
        basNewModel& bModel,
        const cowMapInt2Int& instIds,
        const rgnCSetData& odiSet,
        int numNodes = 0,
        const int* nodeFlag = 0,
        int numElements = 0,
        const int* elementFlag = 0);

public:

    /// Create several mesh parts from one mesh part
    /// by splitting disconnect nodes and element "bodies"
    static int SplitBodies(
        const ptoKPart& fromPart,
        ptoKPartRepository& partRepository,
        const QString& name,
        QString& firstName);
};
#endif