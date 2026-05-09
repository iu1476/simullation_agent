/* -*- mode: c++ -*- */
#ifndef mgtMeshMerger_h
#define mgtMeshMerger_h

//
// Includes
//

// Begin local includes
#include <mutMesherTypes.h>
#include <omuVarrayInt.h>
#include <gslListTransform.h>
#include <gmeTypes.h>
#include <omuObjVarray.h>
#include <cowListInt.h>
//
// Constants
//

//
// Forward declerations
//

class mgtHashTableNodalCoords;
class mgtNodalBinSort;
class gmeMesh;
class bmeMesh;
class bmeNodeData;
class bmeElementClass;
class bmeElementData;
class bmeFEMNodeList;
class bmeFEMConnect;

//
// Class definition
//

class mgtNodeData
{

public:

    mgtNodeData();
    ~mgtNodeData();

    void SetData(const mgtNodeData& obj);
    void SetData(const uint node_id,
        const uint mesh_id,
        const float x1,
        const float y1,
        const float z1,
        bool act,
        float d_2);


    uint nodeId; // 0, 0
    uint meshId; // 4, 1
    float x, y, z; // 8, 2; 12, 3; 16, 4
    bool active; // 20
    bool deactive; // 21
    double dist_2; // 24, 3
};


class mgtNodeDataArray
{
public:
    mgtNodeDataArray(const uint l = 128);
    ~mgtNodeDataArray();

    void AddNode(const uint node_id,
        const uint mesh_id,
        const float x,
        const float y,
        const float z,
        bool active,
        float dist_2);

    void Clear() { numNodes = 0; }
    uint NumNodes() const { return numNodes; }
    mgtNodeData& GetNode(const uint i) const { return nodes[i]; }

    mgtNodeData* nodes; // 0, 0

private:
    uint numNodes; // 8, 2
    uint length; // 12, 3
};



class mgtMeshMerger
{
public:
    //
    // Friends
    //

    //
    // Constructors, Destructor
    //

    mgtMeshMerger(const gmeMesh** this_meshes,
        const uint* inst_ids,
        gslListTransform& xforms,
        const uint num_meshes);

    mgtMeshMerger(const gmeMesh* this_mesh);

    virtual ~mgtMeshMerger();


    //
    // Member functions
    //
        // create a new mesh by merging the nodes of the given meshes.
        // The ith item in arrays of meshes, inst_ids, and xform corresponds
        // to sane instance
    bmeMesh* MergeMeshes(gmeMergeNodesEnm merge_nodes_type,
        const double tol = 10E-6,
        bool remove_duplicate_elements = false);

    //  Find the nodes that will be merged
    void PreviewMergedNodes(const double tol = 10E-6,
        bool remove_duplicate_elements = false,
        bool merge_boundary_only = false);

    bmeMesh* FinalizeMergeMeshes();


    // merge the given nodes of the given mesh
    void MergeNodes(gmeMesh* this_mesh,
        cowListInt& node_ids,
        const double tol,
        bool remove_duplicate_elements,
        const bmeFEMNodeList& bu_nodes);

    void PreviewMergedNodes(cowListInt& node_ids,
        const double tol,
        bool remove_duplicate_elements,
        bmeFEMNodeList* bu_nodes);

    void FinalizeMergeMeshes(gmeMesh* this_mesh,
        cowListInt& node_ids);

    // merge two nodes
    void MergeNodes(gmeMesh* this_mesh,
        const uint node1,
        const uint node2,
        bool remove_duplicate_elements);

    // complete the generation of the merged nodes.
    const int* const* NodalMapping() const { return (const int* const*)nodalMapping; }
    const int* const* ElementMapping() const { return (const int* const*)elementMapping; }

    const uint* InstIds() const { return instIds; }
    uint NumberMeshes() const { return numberMeshes; }

    bmeNodeData* GetMergedNodes();
    bmeElementData* GetMergedElements();

    const gmeMesh** GetMeshes() const { return meshes; }

    bool GetMeshIdFromInstId(const uint inst_id,
        uint& mesh_id);

    omuVarrayInt** GetPreviewMergedNodesIds() const { return previewMergedNodesIds; }
    omuVarrayInt* GetMergedNodesIds() const { return mergedNodesIds; }

    // By default the lowest-labelled nodes are kept (for single mesh).
    // Use this to instead keep the highest-labelled nodes.
    void KeepHighLabels(bool tf = true) { keepHighLabels = tf; }

protected:


    // mapping of old node indices to new indices. 
    // The ith row represent the ith mesh and jth column in the j node
    // in the ith mesh
    int** nodalMapping; // 8, 1
    int** elementMapping; // 16, 2

    // If non-null, merging must respect bottom-up rules
    // i.e. each group of nodes to be merged must include
    // a bottom-up node. 
    
    // deleted bmeFEMNodeList* bottomUpNodes; 


    // meshes and number of meshes to merge, The instance ids corresponding
    // to the meshes being merged
    uint numberMeshes; // 24, 6
    const gmeMesh** meshes; // 32, 4
    uint* instIds; // 40, 5

    // transformations associated with each mesh
    gslListTransform transforms; // 48

    // if true only which nodes should be merged is computed
    bool previewMergedNodes; // 80, 80
    bool previewMergeDone; // 81, 81

    // arrays of ids of the nodes to be merged. Each field contain an array
    // of nodes for the ith instance
    omuVarrayInt** previewMergedNodesIds; // 88, 11

    // array of the node ids after merging applied
    omuVarrayInt* mergedNodesIds; // 96, 12

    // the following is only used when merging nodes of a single mesh
    mgtNodeDataArray* newNodeData; // 104, 13
    int* newNodeIds; // 112, 14

    // tolerance used to compare coordinates, and the square of the tol
    double fpTol, fpTol_2; // 120, 15; 128, 16

    // if true elements that have the same connectivity will be removed
    bool removeDuplicateElements; // 136

    // if true only nodes on the boundary of the mesh will be merged
    bool mergeBndrNodesOnly; // 137

    // if true keep highest node labels; otherwise keep lowest node labels
    bool keepHighLabels; // 138

    // the results of merging
    bmeElementData* newElements; // 144, 18
    bmeNodeData* newNodes; // 152, 19

    mgtHashTableNodalCoords* hashTable; // 160, 20
    mgtNodalBinSort* binSort; // 168, 21

private:

    void ClearDerivedData();
    void MergeNodes(bmeMesh* this_mesh,
        cowListInt& node_ids,
        const bmeFEMNodeList& bu_nodes);

    void LocateMergedNodes(const bmeMesh* this_mesh,
        cowListInt& node_ids);


    void MergeNodes(const uint max_num_nodes);
    void MergeNodesHashTable(const uint max_num_nodes);
    void AppendNodes();
    void MergeBndrNodes(const uint max_num_nodes);
    void MergeBndrNodesHashTable(const uint max_num_nodes);

    void IdentifyDuplicateElements(bool** remove_elements);
    void IdentifyDuplicateElements(bool* remove_elements,
        const gmeMesh* this_mesh,
        const bmeFEMNodeList& nlist);


    void CopyUnprocessedNodes();


    void SetElementData(const uint num_classes);

    void UpdateElementData(bmeMesh* this_mesh);

    bmeElementClass** GetElementClasses(const bmeElementClass** old_classes,
        const uint num_old_classes,
        uint* class_mesh_mapping,
        uint& num_new_classes);

    void SetNodeLabels(bmeNodeData* nodes);

    bool ElementLabelsConflict(const bmeElementClass** oldClasses,
        uint numOldClasses) const;

    void RemoveDuplicateElements(gmeMesh* new_mesh);

    void InitializeBinSort();
    void MergeNodesData();
    void MergeNodesDataAtBin(const uint ix,
        const uint iy,
        const uint iz,
        mgtNodeDataArray& nodes);


    void MergeNodesData(int* new_node_ids,
        const bmeFEMNodeList& bu_nodes);

    void MergeNodesDataAtBin(const uint ix,
        const uint iy,
        const uint iz,
        const bmeFEMNodeList& bu_nodes,
        mgtNodeDataArray& nodes,
        int* nodal_mapping,
        int* new_node_ids);

    void MergeNodeData(mgtNodeData& pivot,
        mgtNodeDataArray& nodes,
        const uint node_id,
        const uint mesh_id,
        const float x,
        const float y,
        const float z);

    bool BottomUpMergingRuleViolated(uint, mgtNodeDataArray&);

    // not implemented
    mgtMeshMerger(const mgtMeshMerger&);
    mgtMeshMerger& operator=(const mgtMeshMerger&);
    bool operator==(const mgtMeshMerger&) const;
    bool operator!=(const mgtMeshMerger&) const;
};

#endif  // #ifdef mgtMeshMerger_h