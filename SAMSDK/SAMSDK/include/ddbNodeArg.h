/* -*- mode: c++ -*- */
#ifndef ddbNodeArg_h
#define ddbNodeArg_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <utiCoordCont3D.h>

#include <cowListInt.h>
#include <bmeNodeData.h>

//
// SECTION: Class definition
//

class ddbNodeArg
{
public:
    ddbNodeArg(const bmeNodeDataCOW& object);
    ddbNodeArg(const utiCoordCont3D& coords,
        int numDim = 3);
    ddbNodeArg(int numDim = 3,
        int initSize = 32);


    /////////////////////////////////////////////////////////////////////
    // Query functions 
    //
    bool HasUserNodeLabel() const;

    void GetUserNodeLabels(cowListInt& nodeLabels) const;
    int GetUserNodeLabel(unsigned int  meshNodeIndex) const;

    virtual unsigned int GetMeshNodeIndex(int  userNodeLabel) const;

    unsigned int NumNodes() const;
    unsigned int Dim() const;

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

    //    bool operator==(const ddbNodeArg& rhs);
    //    bool operator!=(const ddbNodeArg& rhs);

        ///////////////////////////////////////////////
        //
        // Mutator methods
        //

    bool DeleteNode(unsigned int meshNodeIndex);

    void AppendNode(float x,
        float y,
        float z = 0.0);
    void AppendNode(int label,
        const utiCoord3D& coords);
    void AppendNodes(const ddbNodeArg& nodeData);
    void AppendNodes(const utiCoordCont3D& coordList);

    // Set function (returns false if meshNodeIndex is out of range)
    bool SetNodalCoord(unsigned int meshNodeIndex,  // meshNodeIndex = 0,1,..,N-1
        float x,
        float y,
        float z = 0.0);

    void SetUserNodeLabels(const int* labelArray);
    void SetUserNodeLabels(const ddbNodeArg& nodeData);
    void SetUserNodeLabels(const cowListInt& labelArray);

    bmeNodeDataCOW Object() const { return data; }

private:
    bmeNodeDataCOW data; // 8, 1

};
#endif  // #ifdef ddbNodeArg_h