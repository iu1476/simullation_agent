/* -*- mode: c++ -*- */
#ifndef mshNodeData_h
#define mshNodeData_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// Begin local includes


#include <typTypeTag.h>

#include <bmeNodeData.h>
#include <bmeTypes.h>

#include <mshNode.h>
#include <mshTypes.h>
#include <clsUid.h>

//
// Constants
//

class bmeNodeData;

class gmlFaceGI;
class gmlCoedgeGI;

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class mshNodeData : public bmeNodeData
{

public:

    // Constructors, Destructor

        // default constructor. size is the initial length of the Data nodes
    mshNodeData(uint initial_size = 128, double growth_ratio = 2.0);

    // copy constructor
    mshNodeData(const mshNodeData&);
    mshNodeData(const bmeNodeData&);

    ~mshNodeData();

    virtual bmeNodeData* Copy() const;

    // operators

    mshNodeData& operator=(const mshNodeData&);
    bool operator==(const mshNodeData&) const;
    bool operator!=(const mshNodeData&) const;

    // Member functions

        // Append a new node to the Data
    void SetNodeParamPos(const uint i, const float px, const float py) { nodes[i].SetData(px, py); }
    void Append(const float x, const float y, const float z,
        const float px, const float py,
        mshMeshNodeType node_type = msh_Internal);

    void Append(const float x, const float y, const float z,
        mshMeshNodeType node_type = msh_Internal);

    // node is in <x,y> plane. Parametric positions are equal to world
    // positions
    void Append(const float x, const float y,
        mshMeshNodeType node_type = msh_Internal);

    // copy the ith node from the old Data to the new Data
    void Append(const mshNodeData* other_nodes, const uint i);

    // copy the ith node from the old Data to the new Data and the set
    // its type
    void Append(const mshNodeData* other_nodes,
        const uint i,
        mshMeshNodeType node_type);

    // add a new mshNodeData to the current nodes Data. The new Data
    // is added to the end of this nodes Data and the mshNode are stored
    // in the same order as they appear in the argument nodes_Data.
    void Append(const mshNodeData& node_Data);

    virtual void AppendNodes(const utiCoordCont3D& coordList);

    virtual void AppendNode(float, float, float, mshMeshNodeType node_type, int label);

    virtual void AppendNode(float x, float y, float z = 0.0);

    virtual void DeleteNodes(int* node_map_array);
    virtual bool DeleteNode(uint nodeId);

    // Update the position of node, node_id, by averaging it's coordinates
    // with that of other_node_id. Also, the cuurent coordinate get a weight
    // of an integer weight. Note that when weight=1 it is a simple averaging
    void UpdateNodalCoordinates(const uint node_id,
        const mshNodeData* other_nodes,
        const uint other_node_id,
        const uint weight);

    void UpdateNodalCoordinates(const gmlCoedgeGI* this_ce,
        const uint node_id,
        const mshNodeData* other_nodes,
        const uint other_node_id,
        const uint weight);

    // projcet all internal nodes to a surface of a given face
    void ProjectIntNodes(const gmlFaceGI&, bool eval_param = true);

    // project internal nodes to the face not to the surface - important 
    // difference with projection onto surface foir the case of virtual topology
    void ProjectIntNodesOntoFace(const gmlFaceGI&, bool eval_param = true);

    // projcet all nodes to a surface of a given face
    void ProjectNodesOntoSurface(const gmlFaceGI&, bool evel_param = true);

    // projcet all nodes to a surface of a given face
    void ProjectNodesOntoSurface(const gmlFaceGI&,
        const uint* nodes_id,
        const uint num_nodes,
        bool eval_param = true);

    // projcet a node to a surface of a given face
    void ProjectNodesOntoSurface(const gmlFaceGI&,
        const uint nodes_id,
        bool eval_param = true);

    // projcet a node to a curve of a given coedge
    void ProjectNodeOntoCurve(const gmlCoedgeGI&,
        const uint nodes_id,
        const uint close_node);

    void ProjectNodeOntoCurve(const gmlCoedgeGI&,
        const uint nodes_id);


    // Use the parametric coordinate of the nodes to update theire <x,y,z> coordinates
    void SetPositionsFromParam(const gmlFaceGI&);
    void SetPositionsIntNodesFromParam(const gmlFaceGI&);

    void SetNodeArrayFromBmeNodes();

    //  Access methods
    // The length of the array allocated.
    int GetArrayLength() const { return length; }

    // The actual number of nodes in the array.
    int GetMshArraySize() const { return numNodes; }

    mshNode& GetNode(const uint id) const { return nodes[id]; }
    mshNode* GetNodes() const { return nodes; }

    // Get parametric coordinates (returns false if node_id is out of range)
    void GetParamCoords(const uint id,
        float& px,
        float& py) const;

    mshMeshNodeType GetNodeType(const uint id) const;

    float* GetNodalPositions() const;

    float GetParamX(const uint id) const { return nodes[id].paramX; }
    float GetParamY(const uint id) const { return nodes[id].paramY; }

    //     virtual int   GetUserNodeLabel(uint  meshNodeIndex) const;
    //     virtual uint   GetMeshNodeIndex(int  nodeLabel) const;    


    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    mshNodeData* DeepCopy() const
    { 
        return (mshNodeData*)(this->bmeNodeData::DeepCopy()); 
    }

protected:
private:
    int capacity; // 232, 58

    // the length of the Data nodes;
    int length; // 236, 59

    // the speed the array should grow
    double gr; // 240, 30

    // Number of mshNode already stored in the Data. It is assumed
    // that all entries between 0 to numNodes-1 contain a pointer to Node
    int numNodes; // 248, 62

    // an Data of pointers to the mshNode in the sData
    mshNode* nodes; // 256, 32

    // set the length of the Data nodes. If needed it increase its size
    // and copy old nodes
    void SetLength(const int index);

public:

    // Messaging/Database interface
    mshNodeData(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
    clsUid m_ParamXClsUId;
    clsUid m_ParamYClsUid;
    clsUid m_NodeTypeClsUid;
    clsUid m_ParamSetClsUid;
};

#endif  // #ifdef mshNodeData_h