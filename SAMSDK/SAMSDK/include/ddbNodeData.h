/* -*- mode: c++ -*- */
#ifndef ddbNodeData_h
#define ddbNodeData_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <cowCOW.h>

#include <odiKNodeDataShortcut.h>

#include <utiCoordCont3D.h>

#include <cowListInt.h>
#include <bmeNodeData.h>

// Forward declarations
class ddbScopedNodeData;

//
// SECTION: Class definition
//

class ddbNodeData
{
public:
    ddbNodeData(odiKNodeDataShortcut shortcut);

    /////////////////////////////////////////////////////////////////////
    // Query functions 
    //
    bool HasUserNodeLabel() const;

    void GetUserNodeLabels(cowListInt& nodeLabels) const;
    int GetUserNodeLabel(unsigned int  meshNodeIndex) const;

    virtual unsigned int GetMeshNodeIndex(int  userNodeLabel) const;

    unsigned int  NumNodes() const;
    unsigned int  Dim() const;

    // Get Coordinates (returns false if meshNodeIndex is out of range)
    bool GetNodalCoord(unsigned int meshNodeIndex,  // meshNodeIndex = 0,1,..,N-1
        float& x,
        float& y,
        float& z) const;
    bool GetNodalCoord(unsigned int meshNodeIndex,  // meshNodeIndex = 0,1,..,N-1
        float& x,
        float& y) const;

    // Returns false if meshNodeIndex is out of range
    bool AreNodesEqual(unsigned int meshNodeIndex1,
        unsigned int meshNodeIndex2,
        float tolerance) const;

    // Access to the container.
    // DNOTE: Be careful if attempting to generate a copy
    // of the container object. This may result in the
    // generation of a copy of the entire coordinate array.
    const utiCoordCont3D& CoordContainer() const;

    // Operator [] for coords
    utiCoord3D operator[](unsigned int meshNodeIndex) const;

    //    bool operator==(const ddbNodeData& rhs);
    //    bool operator!=(const ddbNodeData& rhs);

        ///////////////////////////////////////////////
        //
        // Mutator methods
        //

    bool DeleteNode(unsigned int meshNodeIndex);

    void AppendNode(
        float x,
        float y,
        float z = 0.0f
    );

    void AppendNodes(const ddbNodeData& nodeData);
    void AppendNodes(const utiCoordCont3D& coordList);

    // Set function (returns false if meshNodeIndex is out of range)
    bool SetNodalCoord(unsigned int meshNodeIndex,  // meshNodeIndex = 0,1,..,N-1
        float x,
        float y,
        float z = 0.0);

    void SetUserNodeLabels(const int* labelArray);
    void SetUserNodeLabels(const ddbNodeData& nodeData);
    void SetUserNodeLabels(const cowListInt& labelArray);

    void SetDimension(int dim);

    odiKNodeDataShortcut Shortcut() const { return shortcut; }

    // Casting operator
    operator ddbScopedNodeData() const;

protected:
    odiKNodeDataShortcut shortcut; // 8, 1

};

// Define class handler
COWCOW_DECL(ddbNodeData);

#endif  // #ifdef ddbNodeData_h