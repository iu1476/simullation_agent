/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: asoK_utils.h
//
// Description:
//     some utilities to fetch parts from various places.
//
#ifndef asoKUtils_h
#define asoKUtils_h

// Begin Local Includes
#include <ptoKPartRepository.h>
#include <rgnCRegionList.h>
#include <cowList.h>
#include <asoKAssemblyShortcut.h>
#include <gslMapString2ListTransform.h>
#include <cowMapString2ListString.h>
#include <ftrPrimaryObjShortcut.h>
#include <gmlInstanceGC.h>
#include <asoKSymConst.h>
#include <rgnKRegion.h>
/* todo
#include <gru_ListSymbolCOW.h>
*/
#include <utlBtreeInt2Ptr.h>

// Forward decls
class asoKAssembly;
class basMdb;
class basNewModel;
class asoFPartInstance;
class gslVector;
class gslStLine;
class gdyCompositeHitSet;
class gmlVertexGI;
class gslPoint;

class omuArguments;
class omuPrimTuple;
class gdyScene;
/*
class rgnK_DisplayRegion;
*/

//
/// Fetch Assembly from the basis to change it
asoKAssembly& asoKGetAssembly(basMdb&, const QString& modelName);

/// Fetch Assembly from the basis to look at
const asoKAssembly& asoKConstGetAssembly(const basMdb&, const QString& modelName);

/// Fetch Assembly from the basis to look at
/// This fetches the mdb inside
const asoKAssembly& asoKConstGetAssembly(const QString& model);
/// Fetch Assembly from a procedure, use current viewport
const asoKAssembly* asoKGetCurrentAssembly();

/*

/// Fetch Assembly, regenerate, display in all viewports
void asoK_RegenerateAssemblyAndDisplay(const QString& modelName);

///
void asoK_DeleteMeshIfNecessary(asoKAssembly& assy);
*/
/// Does the assembly have any instances or reference points
bool asoKHasInstanceOrRefPts(const asoKAssembly& assy);

/// Parse omu arguments
void asoKReadSetOrSurfaceRegion(omuArguments&, basMdb&, const QString&, rgnCRegion&, const char*, bool reinfs = false);

/// Parse omu arguments
void asoKReadSkinOrStringerRegion(omuArguments&, basMdb&, const QString&, rgnCRegion&, const char*);

/// Parse omu arguments
//
void asoKReadSurfaceRegion(
	omuArguments&, basMdb&, const QString&, rgnCRegion&,
	const char*);

/// Parse omu arguments
bool asoKReadSetRegion(omuArguments&, basMdb&, const QString&, rgnCRegion&, const char*);
/*
/// Parse omu arguments
void asoK_ReadPropSurfList(omuArguments &args, rgnC_PropRegionList &a,
			   const char* attName, bool beingCreated,
			   const QString& modelName);

/// Parse omu arguments
void asoK_ReadSetList(omuArguments &args, rgnCRegionList &a,
			   const char* attName, const QString& modelName);

/// Delete named regions and regenerate
void asoK_DeleteRegions(const rgnCRegionList&,
						basMdb& mdb, const QString& modelName);

/// returns false if offset is 0 (instance is in original position)
bool asoK_GetInstanceOffset(const ptoK_Part& part,
			   const asoKAssembly& assy,
			   const gsl_BBox & a_box,
			   gsl_Vector& offset);
			   */

			   //
			   /// Callback to re-wire the geometry and meshes after model copy.
void asoKRewireAssemblyAndMeshCB(basNewModel& model, const QString&);


/// get assembly shortcut from model shortcut
asoKAssemblyInReposShortcut asoKGetAssemblyShortcut(const basNewModelShortcut& modelShortcut);
/// If parts used to create instances have been deleted
/// return true and the list of the corresponding instance names
bool asoKInstancesWithDeletedPart(
	const asoKAssembly& assy,
	cowListInt& deleted
);
/*

int asoK_GetSingleParentInstId(const ftrFeatureList& flist, int featId);

void
asoK_FindLinearPatternTransforms(const asoKAssembly& assy,
				 const cow_ListString& baseInstanceNames,
				 const gsl_Vector& dir1,
				 const gsl_Vector& dir2,
				 int number1,
				 int number2,
				 double spacing1,
				 double spacing2,
				 gsl_MapString2ListTransform& transforms,
				 cow_MapString2ListString& instanceNames);


void
asoK_FindRadialPatternTransforms(const asoKAssembly& assy,
				 const cow_ListString& baseInstanceNames,
				 const gsl_StLine& axis,
				 int number,
				 double totalAngle,
				 gsl_MapString2ListTransform& transforms,
				 cow_MapString2ListString& instanceNames);


cow_ListString asoK_GetInstanceNames(const QString& modelName,
					 const QString& partName);

QVector<int> asoK_GetInstanceIDs(const QString &modelName,
								const QString &partName);

bool asoK_PartInstancedHeavyweight(const ftrPrimaryObject *part,
								   const QString &modelName);

bool asoK_PartInstancedGM(void *partGm, // const gml_GeometricModel*
								   const QString &modelName);

bool asoK_InstanceHasInitialState(const QString& modelName,
				  const QString& partName);
*/
///
// Translates the given instance with the given translation vector.
//
// assy        - Reference to the assembly containing the instance.
// model       - Reference to the model containing the assembly.
// instName    - Name of the instance.
// translation - Translation to be applied to the instance.
// qRegenerate - Flag to indicate if assembly has to be regenerated or not.
//
bool asoKTranslateInstance(asoKAssembly& assy, basNewModel& model, const QString& instName, const gslVector& translation, bool qRegenerate);

///
// Rotates the given instance with the given angle about given axis.
//
// assy          - Reference to the assembly containing the instance.
// model         - Reference to the model containing the assembly.
// instName      - Name of the instance.
// axisPoint     - Center point of rotation.
// axisDirection - Axis direction.
// angle         - Angle of rotation.
// qRegenerate   - Flag to indicate if assembly has to be regenerated or not.
//
bool asoKRotateInstance(asoKAssembly& assy,
	basNewModel& model,
	const QString& instName,
	const gslPoint& axisPoint,
	const gslVector& axisDirection,
	double             angle,
	bool               qRegenerate);
/*
bool
asoK_FindRelatedActiveDependentInstances(const asoKAssembly & assy,
					const QString& depInstName,
					cow_ListString & replateddepInsts);



bool RewireLWInstancesOnAssemblyLoad(const asoKAssembly &, const QString &modelName);

// start surface corresponds with start vertex of coedge
// end surface corresponds with end vertex of coedge
// the primary object should be assembly primary object
void
asoK_GetAttachmentLineSurfaceNames(const asoKAssembly& iAssembly,
								   const rgnKRegion &iRegion,
								   gml_ListComponent& oLines,
								   cow_ListString& oStartSurfNameList,
								   cow_ListString& oEndSurfaceNameList);
*/
int asoKNumberAttachmentNodes(const ftrFeatureList& iFlist, int iInstId);
/* todo
bool
asoK_GetAttachmentNodeNumbers(const ftrFeatureList& iFlist, int iInstId,
		utl_BtreeInt2Ptr*& oAttLineData,
		utl_BtreeInt2Ptr*& oAttPointData,
	int offset);

bool
asoK_V5NodeLabelsConflict(const asoKAssembly &a, const omu_VarrayInt &instIds,
						  omiBlkBitVect &labels);
bool
asoK_V5ElemLabelsConflict(const asoKAssembly &a, const omu_VarrayInt &instIds,
						  omiBlkBitVect &labels);

int
asoK_GetNodeNumAndCoords(int iInstId,
						 const gml_VertexGI& iVertex, gml_ListInstanceGC& ioLineVerts,
						 omu_VarrayInt& ioLineNodeNums,
						 gslPoint& oPt, int& ioLastNodeNum);

void
asoK_GetAttachmentLineSurfaceRegionsAndPoints(const asoKAssembly& iAssembly,
						  const rgnK_DisplayRegion& iRegion,
											  const gdy_Scene& scene,
											  utl_BtreeInt2Ptr& ioRegionCache,
						  rgnCRegionList& oStartSurfRegionList,
						  rgnCRegionList& oEndSurfRegionList,
						  gsl_ArrayPoint& oStartArrayPoint,
						  gsl_ArrayPoint& oEndArrayPoint);
void
asoK_GetAttachmentLineSurfaceRegions(const asoKAssembly& iAssembly,
									 const gml_VertexGI& iStartVt, const gml_VertexGI& iEndVt,
									 rgnCRegion& oStartSurfRegion, rgnCRegion& oEndSurfRegion);

void
asoK_GetAttachmentLineSurfaceNames(const asoKAssembly& iAssembly,
								   const rgnKRegion &iRegion,
								   gml_ListComponent& oLines,
								   cow_ListString& oStartSurfNameList,
								   cow_ListString& oEndSurfaceNameList);

gru_ListSymbolCOW
asoK_GetAttachmentLineSymbols(const rgnCRegion& rgn,
				  double influenceRadius,
				  const gdy_Scene& scene,
							  utl_BtreeInt2Ptr& instIdToVertexRegionPair);

void asoK_BuildDiscreteFastenerSymbolData(
	 gru_ListSymbolCOW&              oSymbols,
	 g3d_ListPoint&                  oPointList,
	 g3d_ListVector&                 oVectorList,
	 const rgnCRegion&              surfaceRegion,
	 const gslPoint&                point,
	 const g3d_Color &               symbolColor,
	 rgnKRegion::rgnK_DisplayFilter entityTypeFilter,
	 double                          influenceRadius,
	 const gdy_Scene&                scene,
	 const asoKAssembly *           assy);

bool asoK_VertexSurfaceRegionPairsFromInstance(int instId,
									 const ftrFeatureList& flist,
									 const QString& subName,
									 utl_BtreeInt2Ptr& instIdToVertexRegionPair,
									 utl_BtreeInt2Ptr*& pairData);

void asoK_MinimizeAllGM(double factor);

void asoK_CleanupDisplay(double factor);

void asoK_MinimizeMemory();

void asoK_SetLinkedInstances(const QString& currentModelName,
							 const cow_ListString& currentInstNames,
							 const cow_ListString& linkedModelNames,
							 const cow_ListString& linkedInstanceNames);

void asoK_SetLinkedInstance(const QString& currentModelName,
							const QString& currentInstName,
							const QString& linkedModelName,
							const QString& linkedInstName);

void asoK_GetLinkedInstances(const QString& currentModelName,
							 cow_ListString& currentInstNames,
							 cow_ListString& linkedModelNames,
							 cow_ListString& linkedInstanceNames);

asoFPartInstance* asoK_CreateInstanceByCopy(const QString& name,
											 const asoFPartInstance* copyInst,
											 QString copyModelName,
											 QString toModelName,
											 QString instPartName,
											 bool linkUsingCopy,
											 bool errors=true);
*/
void asoKUpdateAllLinkedInstancesAndParts(const QString& modelName);

/*
void asoK_SetLightweight(QString modelName,
						 basNewModel& model,
						 asoKAssembly& assy,
						 omiBlkBitVect& instIds);

void asoK_SetHeavyweight(QString modelName,
						 basNewModel& model,
						 asoKAssembly& assy,
						 omiBlkBitVect& instIds);

bool asoK_VerifyLinkedInstance(const QString& modelName,
							   const QString& instName);

cow_ListString asoK_GetActiveMaterialInstNames(const QString& modelName);

// Convenience method for pressure penetration
// Make sure that the points passed in are single points (vertex or node) only.
// Also make sure that the regions that are passed in are valid
bool asoK_ArePointsOnSurface(const rgnKRegion &surfaceRegion,
	const rgnCRegionList &pointRgns,
	const ftrPrimaryObject* po, const QString& modelName);

bool asoK_LinkedInstanceOutOfDate(const QString& modelName,
								  const QString& instName,
								  const QString& linkModelName,
								  const QString& linkInstName);

*/

#endif