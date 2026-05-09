/* -*- mode: c++ -*- */
#ifndef rgnKUtils_h
#define rgnKUtils_h

// Includes

// Begin local includes

#include <gcuScene.h>
#include <bmeTypes.h>
#include <bmgEncodedSurface.h>
#include <cowListInt.h>
#include <cow2DArrayInt.h>
#include <cowMapInt2Int.h>
#include <cowMapString2ListInt.h>
#include <cowMapInt2ListInt.h>
#include <QString>
#include <cowListString.h>
#include <gmlListComponent.h>
#include <omiIntMultiMapInt.h>
#include <omiIntMultiMapPtr.h>
#include <omuVarrayInt.h>
#include <omuVarrayPtr.h>
#include <rgnCRegionType.h>
#include <rgnCSetType.h>
#include <rgnCSpaceDimBits.h>
#include <rgnCTypes.h>
#include <clsxoList.h>
#include <rgnCRegionPair.h>
#include <omuTablePtr.h>
#include <prtFUtils.h>
#include <utlBtreeInt2String.h>
#include <utlBtreeInt2Ptr.h>

// Forward Declarations
class basNewModel;
class bmeMesh;
class ftrPrimaryObject;
class ftrFeatureList;
class QString;
class rgnCRegion;
class rgnFSet;
class gmeRegenerationData;
class gmlVertexGI;
class omuPrimTuple;
class omuArguments;
class rgnKRegion;
class ftrPrimaryObject;
class ftrEvaluatedRep;
class bmgHitRecord;
class gdyEditor;
class gdyDisplayRep;
class rgnFSet;
class rgnKSetIntObj;
class rgnKSurfIntObj;
class gdyCompositeHit;
class gdyCompositeHitSet;
class gmlGeometricComponent;
class gmlInstanceGC;
class pslPickStep;
class brpHitRecord;
class rgnKRegionFragment;
class g3dPoint;
class g3dVector;
class bmeFEMEdgeList;
class gmlCoedgeGI;

CLSxoLIST_ITER_DECL(rgnCRegion, rgnCRegionList);

// Function Declaration
// The arguments name, skin and striger are to be used when creating a
// skin or stringer set.
// *Warning* This should not be set for creating a set ON a skin/stringer
rgnKRegion rgnKCreateRegion(ftrPrimaryObject&,
    const QString& objectName,
    omuArguments& args,
    const char* typeName,
    const char* cmdString,
    const QString& name = "",
    bool skin = false,
    bool stringer = false);

// Creates a region from arguments containing geom/mesh sequences
rgnKRegion rgnKCreateRegion(ftrPrimaryObject&,
    QString,
    omuPrimTuple&,
    const QString& name = "",
    bool skin = false,
    bool stringer = false);

// Creates a region from arguments containing face and edge interface objects
// The arguments name, skin and striger are to be used when creating a
// skin or stringer set.
// *Warning* This should not be set for creating a set ON a skin/stringer
rgnKRegion rgnKCreateGeomRegion(ftrPrimaryObject& po,
    QString,
    omuPrimTuple&,
    bool is_internal = true,
    const QString& name = "",
    bool skin = false,
    bool stringer = false);

//
void rgnKReadGeomSeqTupleToVarray(omuPrimTuple& inTuple,
    omuVarrayPtr& out);

void rgnKReadRegionsToVarray(omuPrimTuple& inTuple,
    omuVarrayPtr& out);

// Get array of hit records from an array of geometry interface objects
void rgnKGetHitRecords(const omuVarrayPtr& geomObjArray,
    omuVarrayPtr& geomHitRecords,
    gdySurfType sType = gdy_INVALID_SURF,
    bool is_excluded = false);

void rgnKGetRefPointHitRecords(const omuVarrayPtr& refPtObjArray,
    omuVarrayPtr& refPtHitRecords);



void rgnKGetHitRecArray(ftrPrimaryObject&,
    omuPrimTuple& tuple,
    omuVarrayPtr& out);  // Hit records


void rgnKReadRegionsToVarray(ftrPrimaryObject&,
    omuPrimTuple& tuple,
    omuVarrayPtr& vx_out, // Interface objects
    omuVarrayPtr& edge_out,
    omuVarrayPtr& face_out,
    omuVarrayPtr& cell_out,
    omuVarrayPtr& refPt_out,
    omuVarrayPtr& mesh_out,
    bool& is_geom_set,
    bool& is_node_set,
    bool& is_elem_set);

bool rgnKAnalyticalRigidSelection(
    const pslPickStep* step,
    const gdyDisplayRep* dispRep);

bool rgnKValidAnalyticalRigidSelection(
    const pslPickStep* step,
    const gdyDisplayRep* dispRep,
    rgnCRegionTypeEnum regionType);

bool rgnKIsSurfaceTuple(omuPrimTuple& tuple,
    const char* typeName); // brpGeomSeq or mes_Seq


void rgnKCreateMeshSetPickData(const cowListInt& ids,
    uint pid,
    const bmeMesh*,
    gdyCompositeHitSet&,
    bmeCType componentType,
    rgnCSpaceBits& space,
    rgnCDimBits& dim);

void rgnKCreateMeshSurfacePickData(const bmgArrayEncodedSurface& surfs,
    uint instId,
    const bmeMesh* mesh,
    gdyCompositeHitSet& pickData,
    int& space,
    int& dim);

rgnCRecoveryEnum rgnKCreateMeshSetFromInternalIds(
    ftrPrimaryObject& part,
    basNewModel& model,
    rgnCSetType setType,
    const QString& setName,
    const cowListInt& internalIds,
    int& setId,
    bool mixTypesIfSetNameExists = false,
    bool internal = false);

rgnCRecoveryEnum rgnKCreateMeshSet(
    ftrPrimaryObject& part,
    basNewModel& model,
    rgnCSetType setType,
    const QString& setName,
    const cowListInt& userLabels,
    int& setId,
    bool mixTypesIfSetNameExists = false,
    bool internal = false);  // for Node+Element sets

rgnCRecoveryEnum rgnKCreateMeshSet(
    ftrPrimaryObject& assy,
    basNewModel& model,
    rgnCSetType setType,
    const QString& setName,
    const cowMapString2ListInt& instanceUserLabelsMap,
    int& setId,
    bool mixTypesIfSetNameExists = false,
    bool internal = false);  // for Node+Element sets

int rgnKCreateMeshSurface(
    ftrPrimaryObject& assy,
    basNewModel& model,
    const QString& surfName,
    const bmgMapString2ArraySurface& faceIdMap,
    bool using_labels = true,
    bool internal = false);  // faceIdMap uses labels rather than ids

bool rgnKCreateMeshSet(
    ftrPrimaryObject& po,
    const QString& poName,
    const QString& setName,
    const QString& modelName,
    const rgnCRegionList& origRegions,
    rgnCRegion& newRegion,
    bool internal = false);

//an unique set name should be provided
//or the set will not be created
bool rgnKCreateSetOnAttachments(
    const ftrPrimaryObject& po,
    int iAttPtsFtrId,
    const QString& iSetName
);

// private utility
void rgnKGetMeshIdsFromUserLabels(
    const bmeMesh* mesh,
    const cowListInt& userLabels,
    bmeCType cType,
    cowListInt& meshIds);  // is filled up by function


void rgnKGetSurfaceIdsFromUserLabels(
    const bmeMesh* mesh,
    const bmgArrayEncodedSurface& userSurfs,
    bmgArrayEncodedSurface& newSurfs);

// Remove a list of entities from node or element sets
void rgnKRemoveMeshEntitiesFromSets(const gdyCompositeHitSet& hitset,
    ftrFeatureList* flist);
void rgnKRemoveMeshEntitiesFromSets(const gdyCompositeHit& compHit,
    ftrFeatureList* flist);

// Remove any nodes or elems belonging to the given instance from any sets.
void rgnKRemoveMeshEntitiesFromSets(const ftrFeatureList* flist, int instId);

// Remove any non-existant nodes/elems for the given instance from any sets.
void rgnKUpdateMeshSets(ftrFeatureList* flist, int instId,
    const gmeRegenerationData* regenData);

// Simply map all element indices in sets/surfaces
void rgnKMapSetElementIndices(
    ftrFeatureList* flist, 
    int instId,
    const cowListInt& elemMap
);

//
// Append the elem_hit_set to all element sets that contain the elem_hit
//
void rgnKAppendToSetsContainingHit(
    gdyCompositeHit* elem_hit,
    gdyCompositeHitSet* elem_hit_set,
    ftrFeatureList* flist
);

void rgnKAppendToSetsContainingHits(const gdyCompositeHitSet* key_hitset,
    const gdyCompositeHitSet* append_hitset,
    ftrFeatureList* flist);

void rgnKAppendToSetsContainingHits2(const gdyCompositeHitSet* key_hitset,
	const gdyCompositeHitSet* append_hitset,
	ftrFeatureList* flist);

void rgnKAppendToContainingSets(const ftrFeatureList* flist,
    int instId,
    const cow2DArrayInt& key_array,
    const cow2DArrayInt& append_array,
    bmeCType ent_type);

//this should be used to delete hit records embedded in a pointer array!!!!
void rgnKDeleteHitRecords(omuVarrayPtr& hit_recs);

// Find out the possiblity mixed dimensionality of the regions owners.
rgnCDimBits rgnKGetRegionParentDim(const ftrFeatureList*, const cowListInt&,
    const bool useGeom = true);

// remove the HitRecords in one list from another list (returns # items removed)
int rgnKRemoveHits(omuVarrayPtr& list, const omuVarrayPtr& killList);

// Get a named region (set or surface)
// the convention for presenting instanced sets in the DB is:
//    <instance name>.<set name>
// regionCode = rgnCUNKNOWN_SET_TYPE | rgnCSURF_SET_TYPE
rgnKRegion rgnKGetRegion(
    const ftrPrimaryObject& po,
    const QString& modelName,
    rgnCSetTypeBits regionCode,
    const QString& string,
    cowListString& ownerNames
);

void rgnKSplitStringIntoInstanceAndRegion(
    const QString& string,
    QString& instName,
    QString& regionName
);

cowListString rgnKSplitStringIntoOwners(const QString& string);

bool rgnkAlignFaceNormals(gdyCompositeHitSet* in_set, const ftrPrimaryObject& po);

/// returns id of set (feature) created, 0 if none
int rgnKCreateColorSet(
    ftrFeatureList* flist,
    const QString name,
    int* rgb
); ///< 3 integers, from 0 to 255

bool
rgnKSingleInstance(const brpHitRecord** hits,
    int num_hits);

QString
rgnKGetLastLine(const QString& string,
    size_t& pos);

QString
rgnKGetStartKeyword(const QString& string);

QString
rgnKReplaceKeywordLastLine(const QString& string,
    const QString& keyword);

QString
rgnKHackVarOutOfTempString(const QString& string);

//
// Create the string that can be used to create temporary objects,
// given two strings typically generated by rgnKCommandObj
QString
rgnKCreateTempGCString(const QString& tmpObjString,
    const QString& rgnObjString,
    const QString& keyword,
    bool single_inst);

//  Remove the lines from the target string that also exists
//  in the source string.
QString
rgnKRemoveDuplicateLines(const QString& target_string,
    const QString& source_string);


void
rgnKReadSetOrSurfaceRegion(omuArguments& args,
    ftrPrimaryObject& po,
    const QString& poName,
    const QString& modelName,
    rgnCRegion& rgn,
    const char* cmd,
    bool allowSet = true,
    bool allowSurface = true);

void
rgnKReadSetOrRegionObject(omuArguments& args,
    const QString& keyword,
    gdyCompositeHitSet& hitset);

void
rgnKReadSetOrRegionTuple(omuArguments& args,
    ftrPrimaryObject& po,
    const QString& poName,
    const QString& modelName,
    rgnCRegionList& rgn,
    const char* cmd);

void rgnKReadRegionPairArray(
    omuArguments& args, 
    ftrPrimaryObject& po,
    const QString& poName, 
    const QString& modelName,
    rgnCRegionPairArray& pairArray, 
    const char* cmd
);

void rgnKCopyRegions(
    rgnCRegionList& regions,
    ftrPrimaryObject& po,
    const QString& modelName
);

void rgnKDeleteRegions(
    const rgnCRegionList& regions,
    const ftrPrimaryObject& po,
    const QString& modelName
);

int rgnKGetUniqueIds(
    const cowMapInt2ListInt& labelMap,
    cowMapInt2ListInt& uniqueMap
);

omuTablePtr* rgnKGetElementCentroids(
    const rgnKRegion& region,
    const ftrPrimaryObject& assembly, 
    const bmeCType& location,
    const bool useAssemblyCoords, 
    bool ignoreExcludedInst
);

omuTablePtr* rgnKGetNodalCoords(
    const rgnKRegion& region,
    const ftrPrimaryObject& assembly, 
    bool useAssemblyCoords,
    bool excludedInst
);

double getSymbolSpacing(
    const gcuScene& 	 // scene in which the symbols are drawn
);

double                           // spacing between symbols
getSymbolSpacing(
    const gcuScene&,          // scene in which the symbols are drawn
    rgnKRegion& region         // region
);

cowListString
rgnKGetInternalSetNamesWithPrefix(const ftrFeatureList& flist,
    const QString& prefix,
    const cowListString& iSetNames);

cowListString
rgnKGetInternalSurfNamesWithPrefix(const ftrFeatureList& flist,
    const QString& prefix,
    const cowListString& iSurfNames);

//either a geometric component or elem face ids can be passed in
//only if geometric component is empty, this method will search the
//elem face ids
bool
rgnKSurfaceSetExists(const ftrFeatureList& flist,
    const cowListString& iSurfNames,
    const gmlInstanceGC& iGC,
    omuVarrayInt& iElemFaceIds,
    QString& oOwnerSurfName);

void
rgnKGetAttStartAndEndSurfName(const ftrFeatureList& iFlist,
    const gmlVertexGI& iStartVt, const gmlVertexGI& iEndVt,
    const cowListString& iSetNames,
    // cowListString& iSurfNames,
                //QString& iSetPrefix,
    const QString& iSurfPrefix,
    QString& oStartSurfName, QString& oEndSurfName);

void
rgnKGetAttStartAndEndSurfRegion(const ftrFeatureList& iFlist,
    const gmlVertexGI& iStartVt, const gmlVertexGI& iEndVt,
    const cowListString& iSetNames,
    const QString& iSurfPrefix,
    rgnCRegion& oStartSurfRegion, rgnCRegion& oEndSurfRegion);


bool rgnKUpdateAttPointSurfaceMapping(ftrFeatureList* ipFlist,
    omiIntMultiMapPtr& iInstIdSurfsVerticesMap);


bool rgnKNewUpdateAttSetAndSurface(ftrFeatureList* ipFlist,
    const prtFSurfsPointsMappingData* ipSurfsPtsData,
    cowListString& ioSetNames,
    cowListString& ioSurfNames,
    cowListString& oGeomMeshMapping,
    rgnKRegionFragment* ipRgnFrag,
    QString& iSubSetSurfName,
    omuVarrayPtr& ioIntAttSets,
    omuVarrayPtr& ioIntAttSurfs);

bool rgnKCleanAndGetInternalAttSetsSurfs(ftrFeatureList* ipFlist,
    cowListString& iIntAttSetNames,
    cowListString& iIntAttSurfNames,
    omuVarrayPtr& oAttSets,
    omuVarrayPtr& oAttSurfs,
    cowListString& oSetNames,
    cowListString& oSurfNames,
    cowListString& oGeomMeshMapping);

bool rgnKNewIntAttSurfaceExists(const ftrFeatureList& flist,
    const prtFSurfsPointsMappingData* ipSurfsPtsData,
    omuVarrayPtr& iIntAttSurfs,
    cowListString& ioSurfNames,
    omuVarrayPtr& ioIntAttVerts,
    cowListString& ioSetNames,
    cowListString& ioGeomMeshMapping);

bool rgnKRegenerateAttSetsAndSurfs(ftrFeatureList* ipFlist,
    omuVarrayPtr& iIntAttSets,
    omuVarrayPtr& iIntAttSurfs,
    cowListString& iSetNames,
    cowListString& iSurfNames,
    cowListString& iGeomMeshMapping);

const QString
rgnKGetUniqueSetSurfName(const ftrFeatureList& flist,
    const cowListString& iSetNames,
    const QString& iSubSetSurfName,
    int& iNumber);

void
rgnKClearAttachmentLinesMaps(omuVarrayPtr& iIntAttSets,
    omuVarrayPtr& iIntAttSurfs,
    cowListString& iGeomMeshMapping);


void
rgnKRemoveAttachmentDuplicateFaces(ftrFeatureList& fList,
    omuVarrayPtr& iSurfList1,
    omuVarrayPtr& iSurfList2,
    omuVarrayPtr& oUniqueSurfList);

void
rgnKRemoveAttachmentDuplicateVertices(ftrFeatureList& fList,
    omuVarrayPtr& iVertexList1,
    omuVarrayPtr& iVertexList2,
    omuVarrayPtr& oUniqueVertexList);


bool
rgnKGetAttLineLabelEdgeIdMap(const ftrFeatureList& fl, int iFtrId,
    const gmlGeometricModel* pGM,
    cowMapInt2Int& oLineLabelEdgeIdMap);

/*todo
bool
rgnKGetVertexSurfaceNamePairs(const ftrFeatureList& iFlist,
    const QString& iSubName,
    utlBtreeInt2String*& oPairs);
bool
rgnKGetVertexSurfaceRegionPairs(const ftrFeatureList& iFlist,
    const QString& iSubName,
    utlBtreeInt2Ptr*& oPairs);
    */
// Convenience method for glphs of pressure penetration
bool rgnKGetPointAndNormal(const rgnKRegion& surfaceRegion,
    const rgnKRegion& pointRegion, const ftrPrimaryObject* po,
    g3dPoint& point, g3dVector& normalAvgDir);

// Convenienece method for glyphs of pressure penetration
void rgnKGetSurfaceEdges(const rgnKRegion& surfaceRegion,
    bmeFEMEdgeList& posSurfEdges, bmeFEMEdgeList& negSurfEdges, int instId);

// Convenience method for glyphs of pressure penetration
bool rgnKGetNormalizedParam(const gmlCoedgeGI* coedge, const gslPoint& point, double& normParam);

// Convenience method for glyphs of pressure penetration
bool rgnKGetGslPointFromRegion(const rgnKRegion& pointRegion, gslPoint& pt,
    int& instId, const ftrPrimaryObject* po);

void rgnKFixFaceCodesForGaskets(const bmeMesh* mesh, bmgArrayEncodedSurface& surfs);

#endif  // #ifdef rgnKUtils_h