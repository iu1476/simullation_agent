/* -*- mode: c++ -*- */
#ifndef gmeMesh_h
#define gmeMesh_h

//
// Includes
//

//
// Begin local includes
//
#include <typTypeTag.h>
#include <omuVarrayInt.h>

#include <bmeTypes.h>
#include <bmeMesh.h>

#include <gmeTypes.h>
#include <clsUid.h>

#include <cowListFloat.h>
#include <clsxpMapInt1DArrayListInt.h>
#include <clsxpMapInt2Int.h>
#include <gmeReinforcementData.h>

//
// Constants
//

//
// Class definition
//
class gmeReinforcement;
class gmeRegenerationData;
class gmeMeshQualityEvaluator;

class bmeElementData;
class bmeElementClass;
class bmeNodeData;
class bmeFEMElemList;
class bmeFEMNodeList;

class ftrFeatureList;
class utiCoordCont3D;

class gslMatrix;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

enum gmeSolverQualityType
{
    gmeSolverPassed = 1,
    gmeSolverWarning,
    gmeSolverError
};

class gmeMesh : public bmeMesh
{
public:

    gmeMesh(uint Id,                   // Id
        uint num_nodes,            // num-nodes
        utiCoordCont3D& coords,    // coordinates
        uint num_classes,          // num-elem-classes
        bmeElementClass** classes,  // elem classes
        bmeMeshType mt = bme_ORPHAN_MESH,  // mesh type: Orphan or Native
        uint numDim = 3,              // dimension
        const gslMatrix* tform = NULL);

    gmeMesh(uint Id,                   // Id
        bmeNodeData* arr,
        bmeElementData* earr,
        bmeMeshType mt = bme_ORPHAN_MESH, // mesh type: Orphan or Native
        const gslMatrix* tform = NULL);

    gmeMesh(bmeMeshType mt);// mesh type: Orphan or Native

    virtual bool HasOrphanElements() const;
    virtual bool HasNativeElements() const;
    virtual bool HasOrphanNodes() const;

    virtual bmeFEMElemList* GetOrphanElements() const;

    virtual bool UpdateGCs(ftrFeatureList* fl, uint id) { return false; }
    virtual bool UpdateElementOrientation() { return false; }
    virtual bool AssociatedWithGeometry() { return false; }
    virtual void ResetOrphanElements();

    int NumOrphanElements() const;

    virtual void GetNativeElements(bmeFEMElemList& list) const;
    virtual void GetOrphanNodes(bmeFEMNodeList& list, bool) const;
    virtual void GetNativeNodes(bmeFEMNodeList& list) const;

    // Default constructor needed for object materialization
    gmeMesh();

    // Warning: This constructor does NOT compute the face list
    // even if the original mesh has it. The caller will need to recompute
    // these lists.
    gmeMesh(const gmeMesh&, uint in_id); // copy constructor
    gmeMesh(const bmeMesh&, uint in_id); // copy constructor

    virtual ~gmeMesh();


    // Member functions

    void AddReinforcement(gmeReinforcement* rnf);
    void SetReinforcements(gmeReinforcementData*);

    bool GetQuality(gmeMQMType criteria, const bmeFEMElemList& elems,
        cowListFloat& values) const;

    void GetQualityMetrics(const uint elem_index,
        float* values) const;

    // replace the mesh quality evaluator with a new one.    
    void SetQualityEvaluator(gmeMeshQualityEvaluator*);

    void ClearQualityEvaluator();

    // get solver checks in a single elements, in a single element class or
    // for the entire mesh
    gmeSolverQualityType GetSolverQualityChecks(const uint elem_id,
        bool& unsupported_elem,
        bool& hasCylindricalElems) const;

    int GetSolverQualityChecks(const uint class_index,
        omuVarrayInt& elem_error_ids,
        omuVarrayInt& elem_warning_ids,
        bool& unsupported_elem,
        bool& hasCylindricalElems,
        bool apply_fast_checks = false,
        bool overwrite_unsupported = false,
        bool update_improve_check_flag = true)const;

    int GetSolverQualityChecks(omuVarrayInt& elem_error_ids,
        omuVarrayInt& elem_warning_ids,
        bool& has_unsupported_elements,
        bool& hasCylindricalElems,
        bool apply_fast_checks = false,
        bool overwrite_unsupported = false) const;

    uint NumSolverChecksSupportedElem() const;

    // return the position of the node in the element's connectivity.
    // Return false is node does not bound element
    bool GetConnectivityPos(uint elem_id,
        uint node_id,
        uint& connectivity_pos) const;

    // Data access methods
    const bmeReinforcementData*
        GetReinforcements() const { return reinforcements; }

    bmeReinforcementData*
        GetReinforcementsNonConst() const { return reinforcements; }

    gmeMeshQualityEvaluator* QualityEvaluator() const;

    bool ElemClassSolverChecksSupported(const uint class_index) const;

    // check whether the mesh quality is acceptable. The mesh does not 
    // produce analysis error and does not have inverted elements.
    bool IsMeshAcceptable(bool analysis_checks_only) const;

    bool Has2ndOrderElem() const;

    bool HasShellElementsOnly() const;

    bool IsEdited() const { return isEdited; }
    void SetIsEdited(bool flag) { isEdited = flag; }

    static int GetTotalNumberOfMeshesInSession();

    void StoreRegenerationData();
    void ClearRegenerationData();
    const gmeRegenerationData* RegenerationData() const { return regenData; }
    void TransferRegenerationData(gmeMesh* fromMesh);

    // Timestamps to track mesh edits for sets/display groups updating.
    enum gmeMeshTSEnum {
        CreationTSEnum = 0,
        AddNodeTSEnum,
        DelNodeTSEnum,
        AddElemTSEnum,
        DelElemTSEnum,
        OrientElemTSEnum,
        FlipNormalTSEnum,
        RenumNodeTSEnum,
        RenumElemTSEnum
    };

    // If no val supplied, update with current time [recommended]
    void UpdateMeshTimeStamp(gmeMeshTSEnum, double val = 0.0);
    double GetMeshTimeStamp(gmeMeshTSEnum) const;
    double GetMeshTimeStamp() const;

    void SetNewestElemIndices(const bmeFEMElemList& indices);
    const bmeFEMElemList* GetNewestElemIndices() const { return newestElemIndices; }
    void SetNewestNodeIndices(const bmeFEMNodeList& indices);
    const bmeFEMNodeList* GetNewestNodeIndices() const { return newestNodeIndices; }

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    gmeMesh* DeepCopy() const
    {
        return (gmeMesh*)(this->bmeMesh::DeepCopy());
    }

    void InvalidateOrphanElemData();



protected:

    // a list of reinforcements
    gmeReinforcementData* reinforcements; // 240, 30

    // pointer to an object that computes the mesh quality - This is
    // not a persistent object. Compute it on the fly
    mutable gmeMeshQualityEvaluator* qualityEvaluator; // 248, 31

    // flag indicating whether the mesh was manually edited. It is the 
    // of each mesh editing tools to set this flag
    bool isEdited; // 256

    // Timestamps for tracking mesh edits. NOT persistent.
    // 264, 33; 272, 34; 280, 35; 288, 36; 296, 37;304, 38; 312, 39; 320, 40; 328, 41
    double creationTS, addNodeTS, delNodeTS, addElemTS, delElemTS, orientElemTS, flipNormalTS, renumNodeTS, renumElemTS;
    bmeFEMElemList* newestElemIndices; // 336, 42
    bmeFEMNodeList* newestNodeIndices; // 344, 43

    double partElemSize; // 352, 44
    bmeFEMElemList* orphanElemtList; // 360, 45
    clsxp1DArrayListInt retainedNodeIds; // 368, 46
    clsxpMapInt1DArrayListInt retainedNodeAndDofs; // 416
    clsxpMapInt2Int retainedDofIdAndDofLabel;  // 448

    QString substructureElemType; // 480, 60; 488, 61
    QString substructureFileName; // 496, 62; 504, 63

    gmeRegenerationData* regenData; // 512, 64

    bool hasOrphanNodes; // 528
    bool orphanNodesFlag; // 529

protected:

    void SetAllElementsOrphan();

private:

    void InitGme();

    // evaluate the mesh quality if not available.
    const float* GetQualityMetric(gmeMQMType) const;

    bool SolverChecksSupported(int jlib) const;

    void ResetHasOrphanNodesFlag();

    // Operators - hidden

    bool operator==(const gmeMesh&) const;
    bool operator!=(const gmeMesh&) const;
    gmeMesh& operator=(const gmeMesh&);


public:

    // Messaging/Database interface
    gmeMesh(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:
    clsUid m_ClsUid;
};


#endif  // #ifdef gmeMesh_h