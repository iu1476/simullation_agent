/* -*- mode: c++ -*- */
#ifndef mgcProcUtilsh
#define mgcProcUtilsh

//
// Forward declerations
//

class bmeMesh;
class bmeFEMElemList;
class bmeTrussOrBeamData;
class mshMesh;
class gmeMesh;
class gmlFaceGI;
class gmlCoedgeGI;
class gmlVertexGI;
class gmlCoedgeList;
class gmlGeometricComponent;
class gmlGeometricModel;
class gmlGCBitVect;
class gdyBitVecCompHit;
class gdyCompositeHit;
class gdyCompositeHitSet;
class ftrPrimaryObject;
class ftrFeatureList;
class mmsMeshRegionList;
class maxMedialAxis;
class omeMesh;
class bmeElementClass;
class gmeMeshUndoWrapper;
class mgtMeshPart;
class mgtMeshPartArray;
class ptoKPart;
class gdyEditor;
//class mgcRegionMeshStats;

//
// Includes
//

// Begin local includes
#include <omiTypes.h>
#include <gmeTypes.h>
#include <omuVarrayInt.h>
#include <omiBlkBitVect.h>
#include <gmlInstanceGC.h>
#include <cowListUint.h>
#include <cowListString.h>
#include <gmlListComponent.h>
#include <gslUtils.h>
#include <shpTypes.h>
/* todo
#include <mgcRegionMeshStats.h>
*/
#include <mgcTypes.h>
#include <omiIntTablePtr.h>

// This function updates the transient mesh data
// e.g. mesh technique, mesh regions, mesh seeds
extern void
mgcUpdateTransientMeshData(const gmlListComponent&);


// Performs the update on the current assembly
extern void
mgcUpdateTransientMeshData(const ftrPrimaryObject*);

extern void
mgcUpdateTransientMeshData(mgtMeshPart& part);

extern void
mgcClearTransientMeshData(const gmlListComponent&);


extern bool
mgcDiscreteRigidSurface(const gmlGeometricComponent*);

extern bool
mgcDiscreteRigidSurface(const gmlGeometricModel*);

extern bool
mgcDiscreteRigidSurface(const gmlListInstanceGC&);

extern bool
mgcSolidDiscreteRigidSurface(const gmlGeometricComponent*);

extern bool
mgcSolidDiscreteRigidSurface(const gmlGeometricModel*);

extern bool
mgcSolidDiscreteRigidSurface(const gmlListInstanceGC&);

extern void
mgcSetNonSolidDiscreteRigidSurface(gmlListInstanceGC&,
    gmlListInstanceGC&);

extern bool
mgcEulerianBody(const gmlListInstanceGC&);

extern bool
mgcEulerianBody(const gmlGeometricComponent*);

extern bool
mgcAnalyticRigidSurface(const gmlGeometricComponent*);

extern bool
mgcAnalyticRigidSurface(const gmlGeometricModel*);

extern bool
mgcAnalyticRigidSurface(const gmlListInstanceGC&);

extern void
mgcSetNonAnalyticRigidSurface(gmlListInstanceGC& regions,
    gmlListInstanceGC& nonanalyticregions);

extern bool
mgcAnalyticRigidSurface(const mgtMeshPartArray& parts,
    bool& allanalytic);

// check if the given gc is bounded by any of the given coedges
extern bool
mgcIsRegionBoundedByCoedges(const gmlInstanceGC thisgc,
    const gmlListInstanceGC& coedgelist);

// Returns an array of regions (Faces or Cells) that are bounded
// in part by the given array of coedges.
extern gmlListInstanceGC
mgcGetRegionsFromCoedges(const gmlListInstanceGC& coedgelist);

extern gmlListInstanceGC
mgcGetMeshedRegionsFromCoedges(const ftrPrimaryObject* assy,
    const gmlListInstanceGC& coedgelist,
    bool dropbottomup = true);


extern mmsMeshRegionList*
GetSwpRgAtEdge(const gmlCoedgeGI* coedge);

extern mmsMeshRegionList*
GetAllSwpRg(const gmlCoedgeGI*,
    gmlCoedgeList*,
    cowListUint&);

// OBSOLETE FUNCTION
extern mmsMeshRegionList*
GetAllSwpRg(const gmlCoedgeGI*,
    gmlCoedgeList*);


extern mmsMeshRegionList*
GetSwpRev1DRgAtEdge(
    const gmlCoedgeGI* coedge);


extern mmsMeshRegionList*
GetAllRvlv1DRg(const gmlCoedgeGI*,
    gmlCoedgeList*);


//     Return true if the current Assembly contains a single part instance.
extern bool
mgcSingleRegionInPO(const ftrPrimaryObject*);


//     Return true if the current Assembly contains a single part instance.
extern bool
mgcSinglePartInPO(const ftrPrimaryObject*);


extern bool
mgcPOHasGeometry(const ftrPrimaryObject*);

// Assuming that the assembly contain a single part then this method returns
// that part
extern mgtMeshPart
mgcGetSinglePartInPO(const ftrPrimaryObject*);

extern mgtMeshPart
mgcGetSingleNativePartInPO(const ftrPrimaryObject*);


//     Assuming that the assembly contain a single region then this method 
//     returns this region
extern gmlInstanceGC
mgcGetSingleRegionInPO(const ftrPrimaryObject*);


// Get all cells/faces/edges for the given part instance that contain a mesh
extern void mgcGetMeshedCells(const mgtMeshPart&,
    gmlListInstanceGC&,
    bool dropbottomup = true);
extern void mgcGetMeshedBUCells(const mgtMeshPart&,
    gmlListInstanceGC&);
extern void mgcGetMeshedFaces(const mgtMeshPart&, gmlListInstanceGC&);
extern void mgcGetMeshedEdges(const mgtMeshPart&, gmlListInstanceGC&);
extern void mgcGetMeshedRegions(const mgtMeshPart&,
    gmlListInstanceGC&,
    bool dropbottomup = true);

// Returns TRUE if any coedge of the given entity bounds regions
// which have a mesh
extern bool
mgcEdgesOfEntityBoundMeshes(const ftrPrimaryObject*,
    const gmlGeometricComponent* gc,
    uint instid,
    bool ignorebottomup);


// Returns TRUE if any of the given coedges bound regions
// which have a mesh

extern bool
mgcEdgesBoundMeshes(const ftrPrimaryObject*,
    const gmlListInstanceGC&,
    bool ignorebottomup);


// Save the given mesh into the catalog.

extern void
mgcSaveMeshIntoCatalog(
    mgtMeshPart& part,
    mshMesh* thismesh,
    gmeMeshUndoWrapper* undo = 0);



//     Print some basic information on the selected region
extern void
mgcQueryRegion(const mgtMeshPart& part, const gmlGeometricComponent* gc,
    uint layerId);
/*
extern mgcRegionMeshStats
mgcQueryMesh( const ftrPrimaryObject *ipPrimObj,
               const gdyCompositeHitSet *ipHitSet,
           mgcRegionMeshStatsList &oDetailedMeshStats,
           bool iDetailedReport = false );

extern mgcRegionMeshStats
mgcQueryMesh( const ftrPrimaryObject *ipPrimObj,
           const gdyCompositeHit *ipHit,
           mgcRegionMeshStatsList &oDetailedMeshStats,
           bool iDetailedReport = false );


extern mgcRegionMeshStats
mgcQueryMeshFromPartsOrPartInstances(uint instId, const mgtMeshPart& iMeshPart);

// This method works only on GCs of the same instance
extern mgcRegionMeshStats
mgcQueryMeshFromGeometricRegions(uint instanceId, gmlListInstanceGC iGCList ,
                  const mgtMeshPart& iMeshPart,
                  mgcRegionMeshStatsList &oDetailedMeshStats,
                  bool isSkin = false, bool isStringer = false, uint layerId = 0,
                  bool iDetailedReport = false);

extern mgcRegionMeshStats
mgcQueryMeshFromElements(uint instanceId,
              const gdyBitVecCompHit *ipBitVecCompHit,
              const mgtMeshPart& iMeshPart,
              mgcRegionMeshStatsList &oDetailedMeshStats,
              uint layerId, bool iDetailedReport = false);
*/
extern cowListUint
mgcGetElementClasses(const bmeFEMElemList& iElems);

extern void
mgcGetElemClassesAndNumElementsPerClass(const bmeFEMElemList& iElems,
    cowListUint& oElemClasses,
    cowListUint& oNumElemsPerClass);

int
mgcShapePrimitiveIndex(shpPrimitiveEnum shp);

//////////////////////////////////////////////////////////////////////
// Name: Dhiraj Nahar
// Date: May 25, 2007
// Description:
//         Input arguments:
//             bmeMesh *ipMesh - mesh pointer
//	       const cowListUint &iClassIndices - element class indices
//             bool useNumElemsPerClass
//                   - if true, use the number of elements per class from the list to find the elements per shape
//                   - if false, get ALL the elements per class to find the elements per shape
//             const cowListUint &iNumElemsPerClass - use this list to get the element per class
//                      to find the elements per shape          
//         Output arguments:
//             omuVarrayPtr &oShapes -- element shapes
//             cowListUint &oNumElemPerShape - number of elements per shape
//	       omiBlkBitVect &oBndryShapes - vector indicating which shapes are boundary shapes
static uint
mgcSummarizeShapes(const bmeMesh* ipMesh,
    const cowListUint& iClassIndices,
    omuVarrayPtr& oShapes,
    cowListUint& oNumElemPerShape,
    omiBlkBitVect& oBndryShapes,
    bool useNumElemsPerClass = false,
    const cowListUint& iNumElemsPerClass = cowListUint());

extern void
mgcDelTriFace(mgtMeshPart&,
    int facenumber, int, int);

extern maxMedialAxis*
mgcGenMatFace(const mgtMeshPart&,
    int facenumber);

extern void
mgcComputeMeshQuality(
    const mgtMeshPart& thispart,
    gmeMQMType criteria,
    double& average,
    float& worst,
    uint& numelements);

extern void
mgcComputeMeshQuality(
    const mgtMeshPartArray& parts,
    gmeMQMType criteria,
    float& average,
    float& worst);


extern int mgcNumOrphanElemsInPO(const ftrPrimaryObject*);


extern const gmlGeometricComponent**
mgcGetGCArrayFromIgcList(const gmlListInstanceGC&,
    int&);

extern bool mgcEdgesBoundAnalyticRigidPart(
    const gmlListInstanceGC& coedgelist,
    bool& allboundedanalytic
);


extern bool
mgcDisplayBody(const ftrPrimaryObject* thepo,
    const gmlListInstanceGC& thisigclist);

extern void
mgcSetNonDisplayBody(const ftrPrimaryObject* thepo,
    gmlListInstanceGC& thisigclist,
    gmlListInstanceGC& nondisplaybody);

//  Returns TRUE if the any of the active elements
//  associated with the GC is unknown.
extern bool
mgcGCHasUnknownActiveElem(gmlInstanceGC); // Given GC


extern bool
mgcGCHasUnknownActiveElem(gmlInstanceGC,     // Given GC
    cowListString&);   // Returned list of Unknown shapes

extern bool
mgcRemoveLowerDimGCs(gmlListInstanceGC& gcs, bool allowPreview = false);

extern void
mgcGetUnknownElemShapes(const gmlListInstanceGC&,
    cowListString&);

extern bool
mgcHasEditedMesh(const ftrPrimaryObject* assy,
    const gmlListInstanceGC& gcs);


extern bool
mgcHasEditedMesh(const mgtMeshPartArray parts);

extern int
mgcGetNumIncompInterfaces(const mgtMeshPart& part);

extern int
mgcGetNumIncompInterfaces(const mgtMeshPartArray& parts);

extern bool
mgcPartInstancedHeavyweight(const ptoKPart* part,
    const gdyEditor* editor);

extern bool
mgcValidMeshRegions(const gmlListInstanceGC& gcs);

extern bool
mgcIsEdge(const gmlInstanceGC& gc);


extern void
mgcSubtractGCsFromList(const gmlListInstanceGC& igclist,
    const gmlListInstanceGC& droppedlist,
    gmlListInstanceGC& remaininglist);

extern void mgcMassPropertiesErrors(
    const omiBlkBitVect iErrors,
    bool& oThicknessError,
    bool& oDensityError,
    bool& oIncompleteValues
);

extern QString mgcGetMassPropertiesErrorEnum(
    uint iErrorId,
    mgcMassPropertiesErrorEnm& oErrorEnm,
    bool& oUnitThickness,
    bool& oUnitDensity,
    bool& oIncompleteValues
);

extern bool mgcGetAreaVolumeMassFromGCs(
    const ftrPrimaryObject* ipPrimaryObj,
    uint iInstanceId,
    gmlGCBitVect iGCVect,
    double iThickness, //not used for beams/trusses
    double iDensity, double iMassPerUnitArea, //not used for beams/trusses
    bmeTrussOrBeamData* ipTrussBeamData,
    const int* ipEntityMapList,
    const double* ipDirCosinesList, //direction cosines for beams/trusses
    const omiBlkBitVect iReinfGCs, //GCs that are reinforcement GCs - Gdy GC Id
    double& oShellArea,
    gslPoint& oShellAreaCentroid,
    double& oSolidFacesArea,
    //double& oProfileCSArea,
    gslPoint& oSolidFacesCentroid,
    double& oVolume,
    gslPoint& oVolumeCentroid,
    double& oMass,
    gslPoint& oCenterOfMass,
    double*& opMomentOfInertia, //size is 6
    omiBlkBitVect& oErrors,
    bool iUseMesh,
    gslFacetingAccuracy iRelAcc,
    double& oMassFromAreaDensity
);

extern bool
mgcGetAreaVolumeMassFromOrphanMesh(const ftrPrimaryObject* ipPrimaryObj,
    uint iInstanceId,
    const gdyBitVecCompHit* ipBitVecCompHit,
    gdyCompHitType iCompHitType,
    double iThickness,
    double iDensity, double iMassPerUnitArea,
    bmeTrussOrBeamData* ipTrussBeamData,
    const int* ipEntityMapList,
    const double* ipDirCosinesList, //direction cosines for beams/trusses
    double& oShellArea,
    gslPoint& oShellAreaCentroid,
    double& oSolidFacesArea,
    //double& oProfileCSArea,
    gslPoint& oSolidFacesCentroid,
    double& oVolume,
    gslPoint& oVolumeCentroid,
    double& oMass,
    gslPoint& oCenterOfMass,
    double*& opMomentOfInertia, //size is 6
    omiBlkBitVect& oErrors,
    bool iUseMesh,
    gslFacetingAccuracy iRelAcc,
    double& oMassFromAreaDensity);

extern double
mgcGetRelativeAccuracy(gslFacetingAccuracy iRelAcc);

extern bool
mgcHasReinforcements(const ftrPrimaryObject* ipPrimaryObj,
    const gdyCompositeHitSet* ipCompHitSet);

extern void
mgcHasShellAndSolidFaces(const ftrPrimaryObject* ipPrimaryObj,
    const gdyCompositeHit* ipHit,
    bool& iHasShellFaces,
    bool& iHas2DSolidFaces,
    bool& iHas3DSolidFaces);

bool mgcContainsFaces(
    const ftrPrimaryObject* ipPrimaryObj,
    const gdyCompositeHitSet* ipHitSet,
    bool& oShellFaces, 
    bool& oSolidFaces,
    bool& o2DSolidFaces, 
    bool& o3DSolidFaces,
    bool& oAllGeomShellFaces
);



extern bool
mgcHas2DOrShellElements(const omiBlkBitVect* ipBlkBitVec,
    const gmeMesh* ipMesh);

//////////////////////////////////////////////////////////////////////
// Name: Dhiraj Nahar
// Date: July 29, 2007
// Description:
//         Input arguments:
//             ftrPrimaryObject
//	       gdyCompositeHitSet
//         Output arguments:
//             oLength - length of wires, and any edges part of composite hit set
//             oArea - area of shells and any faces part of composite hit set
//	       oVolume - volume of any cells and elements part of composite hit set
//                     - for orphan mesh shell elements, a thickness of 1.0 is assumed
extern bool
mgcGetLengthAreaVolume(const ftrPrimaryObject* ipPrimObj,
    const gdyCompositeHitSet& iHitSet,
    double& oLength, double& oArea, double& oVolume,
    bool iUseMesh = false,
    gslFacetingAccuracy iRelAcc = gsl_Fine,
    double iThickness = 1.0, double iDensity = 1.0);

//This method is just for 3D solids.
//There can be 2D solid continuum elements - we treat them same as shell,
//because they need a thickness and we compute area and volume for them.
//Wires are okay
bool mgcNoShellsOr2DSolids(const ftrPrimaryObject* ipPrimaryObj,
    const gdyCompositeHitSet* ipCompHitSet);

//this method currently works only for geometry and element faces
//all other entities are ignored
extern void
mgcFindNeighboringFaces(const ftrFeatureList& flist,
    const gdyCompositeHitSet& iHitSet,
    gdyCompositeHitSet& oFaceHS);

extern bool mgcValidProfiles(
    bmeTrussOrBeamData* ipTrussBeamData, 
    omiBlkBitVect& oErrors
);

bool mgcContainsReferenceBody(
    const ftrPrimaryObject* primaryobj,
    const gdyCompositeHitSet* hitset
);

void mgcRemoveRefBodyEntities(
    const ftrPrimaryObject* primaryobj,
    const gdyCompositeHitSet* ihitset,
    gdyCompositeHitSet& ohitset
);

#endif  // #ifdef mgcProcUtils_h