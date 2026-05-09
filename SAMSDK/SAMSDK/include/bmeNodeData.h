/* -*- mode: c++ -*- */
#ifndef bmeNodeData_h
#define bmeNodeData_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <clsIntCOW.h>
#include <bmeTypes.h>
#include <idbUtils.h>
#include <utiCoordCont3D.h>
#include <clsxp1DArrayListInt.h>
#include <g3dSphere.h>
#include <gslBBox.h>
#include <cowIntTableInt.h>
#include <cowCOW.h>
#include <clsUid.h>
//
// SECTION: Forward declarations
//
// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// SECTION: Forward declarations
//
// Forward declarations


//
// SECTION: Class definition
//

class bmeNodeData
{
public:
    bmeNodeData(const utiCoordCont3D& coords, uint numDim = 3);
    bmeNodeData(uint numDim = 3, uint initSize = 32);
    bmeNodeData(const bmeNodeData& copy);

    virtual bmeNodeData* Copy() const;

    virtual ~bmeNodeData();

    /////////////////////////////////////////////////////////////////////
    // Query functions 
    //
    inline bool HasUserNodeLabel() const;

    void GetUserNodeLabels(cowListInt& nodeLabels) const;
    virtual inline int GetUserNodeLabel(uint meshNodeIndex) const;
    int GetMinUserNodeLabel() const;
    int GetMaxUserNodeLabel() const;
    int CheckUserNodeLabels(const cowListInt& labels) const;
    virtual uint GetMeshNodeIndex(int  userNodeLabel) const;

    virtual inline uint  NumNodes() const;
    uint  Dim() const { return numDim; }

    // Get Coordinates (returns false if meshNodeIndex is out of range)
    virtual bool GetNodalCoord(uint meshNodeIndex,  // meshNodeIndex = 0,1,..,N-1
        float& x,
        float& y,
        float& z) const;
    virtual bool GetNodalCoord(uint meshNodeIndex,  // meshNodeIndex = 0,1,..,N-1
        float& x,
        float& y) const;

    // Returns false if meshNodeIndex is out of range
    virtual bool AreNodesEqual(uint meshNodeIndex1,
        uint meshNodeIndex2,
        float tolerance) const;

    const g3dSphere& Extent() const;
    void InvalidateExtent();
    void ComputeExtent();
    gslBBox GetBBox() const;
    // Access to the container.
    // DNOTE: Be careful if attempting to generate a copy
    // of the container object. This may result in the
    // generation of a copy of the entire coordinate array.
    virtual inline const utiCoordCont3D& CoordContainer() const;
    // Operator [] for coords
    virtual inline utiCoord3D operator[](uint meshNodeIndex) const;

    ///////////////////////////////////////////////
    //
    // Mutator methods
    //

    virtual bool DeleteNode(uint meshNodeIndex);

    virtual void AppendNode(float x,
        float y,
        float z = 0.0);
    virtual void AppendNode(float x,
        float y,
        float z,
        int label);
    virtual void AppendNodes(const bmeNodeData& nodeData);
    virtual void AppendNodes(const utiCoordCont3D& coordList);

    // Set function (returns false if meshNodeIndex is out of range)
    virtual bool SetNodalCoord(uint meshNodeIndex,  // meshNodeIndex = 0,1,..,N-1
        float x,
        float y,
        float z = 0.0);

    bool SetUserNodeLabels(const int* labelArray);
    bool SetUserNodeLabels(const bmeNodeData& nodeData);
    bool SetUserNodeLabels(const cowListInt& labelArray);
    bool SetUserNodeLabel(uint idx, int label);

    void SetDimension(uint dim);

    //////////////////////////////////////////////////////
    // Compress array of coordinates in order to delete nodes
    //
    // populates an array of integers that contains the new indeces in the table of nodes for
    // those nodes that will not be be deleted. For those nodes that will be deleted, the element of 
    // the array will be -1 
    virtual void DeleteNodes(int* node_map_array);

    // The next available label is a highwater mark used so new nodes are
    // assigned IDs distinct from any previously used IDs.  Only modify
    // if you have a good reason to do so.
    int NextLabel() const { return _nextAvailableLabel; }
    void ResetNextLabel(int next = 0);   // Zero == current max label + 1

        ///////////////////////////////////////////////
    //
    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    bmeNodeData* DeepCopy() const 
    {
        return (bmeNodeData*)DDBDeepCopyPtr(this, DynTypeId());
    }

    bool operator==(const bmeNodeData&) const;
    bool operator!=(const bmeNodeData&) const;

public: // Database interface
    bmeNodeData(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;


protected:
    // DNOTE: Coordinates are accessed by coord[space][node].
    utiCoordCont3D coordinates; // 8

    clsxp1DArrayListInt userNodeLabels; // 128
    int _nextAvailableLabel; // 176, 44

    uint numDim; // 180, 45
    g3dSphere extent; // 184
    // Inverse mapping for node-labels.
    bool mapUpdated; // 204, is map up-to-date? 
    cowIntTableInt label2IdMap; // 208
    void UpdateMap() const;

    // Operators -- hidden
    bmeNodeData& operator=(const bmeNodeData&);

private:
    clsUid m_ClsUid;
};

COWCOW2_DECL(bmeNodeData, cowVirtual);


//
// SECTION: Inlines
//

inline int bmeNodeData::GetUserNodeLabel(uint meshNodeIndex) const
{
    if (HasUserNodeLabel())
        return userNodeLabels.ConstGet(meshNodeIndex);
    return meshNodeIndex + 1;
}

inline utiCoord3D bmeNodeData::operator[](uint meshNodeIndex) const
{
    return coordinates[meshNodeIndex];
}

inline bool bmeNodeData::HasUserNodeLabel() const
{
    return (userNodeLabels.Length() > 0 &&
        userNodeLabels.Length() == coordinates.NumCoord());
}

inline uint bmeNodeData::NumNodes() const
{
    return coordinates.NumCoord();
}

inline const utiCoordCont3D& bmeNodeData::CoordContainer() const
{
    return  coordinates;
}

#endif  // #ifdef bme_NodeData_h