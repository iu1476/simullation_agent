/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: ptoK_utils.h
//
// Description:
//     some utilities to fetch parts from various places.
//
#ifndef ptoKUtils_h
#define ptoKUtils_h

// Begin Local Includes
#include <ptoKPartRepository.h>
#include <QString>

// Forward decls
class ptoKPart;
class basNewModel;
class basMdb;
class ptoCPartAttribute;
class ptoCPartAttributeList;
class ftrPrimaryObject;
class ftrFeatureList;
class gdyCompositeHitSet;
class odiKModel;
class omeMesh;
class gmeMesh;
class gmlGeometricModel;

//
// Helper functions for fetching the Part Repository from the basis.
//
ptoKPartRepository& ptoKGetPartRepos(basMdb&, const QString &modelName);

const ptoKPartRepository& ptoKConstGetPartRepos(const basMdb&, const QString &modelName);

const ptoKPartRepository& ptoKConstGetPartRepos(const QString &model);

//
// Helper functions to fetch the "current" part, that is the part that
// is associated with the current viewport.
//
const ptoKPart* ptoKGetCurrentPart();

// pointer because part may not exist
const ptoKPart* ptoKConstGetPart(const QString& modelName, const QString& partName);

//
// Determine the space (dimension) and the analysis type of a part
// imported from given ODB file
//

/*
int
ptoK_GetOdbPartDimensionalityAndAnalysisType(
    const QString& fileN,         // given ODB file name
    bdoSpace& dim_space,
    bdoAnalysis & analysis_type,
    bool& withTwist,
    int meshIndex,
    const odiK_Model* model,
    bool throwExecpt=true); // throw exception if error in loading part 
	*/
//
// Return info about the part attribute
//

QString ptoKPartAttributeInfo(const ptoCPartAttribute& att, const ftrPrimaryObject& part, const QString& modelName);

//
// Remove index from part attribute list
//

void ptoKRemoveIndexFromAttributeList(ptoCPartAttributeList& list, int i, ftrPrimaryObject& part, const QString& modelName, basNewModel &model);

//
// Compress part attribute list
//

void ptoKCompressAttributeList(ptoCPartAttributeList& list, const QString& modelName, const ptoKPart& part );

/* todo
// Build skin elements on an orphan mesh
void ptoKBuildOMEReinforcements(const ftrPrimaryObject &po, ome_Mesh *orphan_mesh );
*/
gmlGeometricModel* ptoKGetGM(ptoKPart& part);
const gmlGeometricModel* ptoKConstGetGM(const ptoKPart& part);
gmeMesh* ptoKGetMesh(ptoKPart& part);
const gmeMesh* ptoKConstGetMesh(const ptoKPart& part);

void ptoKFirePartQuery(const QString& modelName, const QString& partName);

// Changes "Eulerian" analysis type to "Deformable body"
// if non-eulerian elements are present in the part
void ptoKModifyEulerianType(ftrPrimaryObject * po);

void ptoKGetLinkedParts(const QString& currentModelName, QStringList& currentPartNames, QStringList& linkedModelNames, QStringList& linkedPartNames);

/* todo
// Get hits corresponding to all reinforcements in a part
// Designed and Tested for geometry based reinforcements
void ptoK_GetPartReinforcementGCHits(const ftrPrimaryObject * po, gdy_CompositeHitSet &hitset);

// Get hits corresponding to all regions that can be assigned sections
void ptoK_GetPartAssignableSectionHits(const ptoKPart *part, gdy_CompositeHitSet &hitset);
*/
#endif
