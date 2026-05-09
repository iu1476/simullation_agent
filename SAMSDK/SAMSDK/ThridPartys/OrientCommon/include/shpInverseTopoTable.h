#ifndef BMEINVERSETOPO_H
#define BMEINVERSETOPO_H
//
// Begin Local Includes
//
//
// forward declarations
//

class shpTopology;

struct shpFaceEdge
{
    unsigned char faceIdx;
    unsigned char edgeIdx;
};

struct shpFaceEdgePtr
{
    int numFaceEdge;
    shpFaceEdge* faceEdge;
};

class shpInverseTopoTable
{
    // 392 in shpShape
private:
    int numEdgesPerElem; // 8, 2
    int numUniqueEdgesPerElem; // 12, 3
    int numCornersPerElem; // 16, 4
    int numUniqueMasks; // 20, 5
    unsigned int* uniqueMasks; // 24, 3
    int numNonUniqueMasks; // 32, 8
    unsigned int* nonUniqueMasks; // 40, 5
    int faceFromNodesSize; // 48, 12
    int* faceFromNodesTable; // 56, 7
    shpFaceEdgePtr* edgesFromNodesPtrs; // 64, 8
    int edgeFromNodesSize; // 72, 18
    shpFaceEdge* edgesFromNodesTable; // 80, 10
    shpFaceEdge* edgeFromNodesTable; // 88, 11
    unsigned int edgesMask; // 96, 24
    unsigned int facesMask; // 100, 25
    int* faceNodeMaskTable; // 104, 13 
    int* edgeNodeMaskTable; // 112, 14
    int* faceEdgeMaskTable; // 120, 15
    int* edgeFaceMaskTable; // 128, 16
    int* faceCornersTable; // 136, 17
    int* faceNCornersTable; // 144, 18
    int* edgeEndsTable; // 152, 19

    //private copy constructor stub
    shpInverseTopoTable(const shpInverseTopoTable&) {}

    //private table building functions based on shape dimensionality
    void Build3DTables(const shpTopology& topo);
    void Build2DTables(const shpTopology& topo, int);
    void Build1DTables(const shpTopology& topo, int);
    void Build0DTables(const shpTopology& topo);


protected:

    //constructor
    shpInverseTopoTable();

    //destructor
    virtual ~shpInverseTopoTable();

    //build tables from topology
    void BuildTables(const shpTopology& topo);


public:

    // inverse topology methods
    void UniqueEdge(unsigned int& edge_mask) const;

    void NonUniqueEdge(unsigned int& edge_mask) const;

    inline void FaceFromNodes(int nd1, int nd2, int nd3, int& face) const
    {
        unsigned int idx = nd1 + (nd2 << 4) + (nd3 << 8);
        face = idx < faceFromNodesSize ? faceFromNodesTable[idx] : 6;
    }

    void EdgesFromNodes(int nd1, int nd2, int& cnt, int* face,
        int* edge) const;

    inline bool EdgeFromNodes(int nd1, int nd2, int& face, int& edge) const
    {
        int idx = nd1 + (nd2 << 4);
        if (idx < edgeFromNodesSize) {
            shpFaceEdge fced = edgeFromNodesTable[nd1 + (nd2 << 4)];
            face = fced.faceIdx;
            edge = fced.edgeIdx;
        }
        else {
            face = 6;
            edge = 4;
        }
        return (face != 6);
    }

    void EdgesFromNode(int nd, int& count, int* faces, int* edges) const;


    inline unsigned char  FacesMask() const
    {
        return facesMask;
    }

    inline unsigned int EdgesMask() const
    {
        return edgesMask;
    }

    inline unsigned char FaceMaskFromNode(int nodeIndex) const
    {
        return faceNodeMaskTable[nodeIndex];
    }

    inline int EdgeMaskFromNode(int nodeIndex) const
    {
        return edgeNodeMaskTable[nodeIndex];
    }

    inline unsigned char  FaceMaskFromEdge(int face, int edge) const
    {
        return edgeFaceMaskTable[(face << 2) + edge];
    }

    inline unsigned int EdgeMaskFromFace(int faceIndex) const
    {
        return faceEdgeMaskTable[faceIndex];
    }

    inline void EdgeEnds(int faceIndex, int edgeIndex, int ends[2]) const
    {
        int* ptr = edgeEndsTable + ((faceIndex << 3) + (edgeIndex << 1));
        ends[0] = *ptr++;
        ends[1] = *ptr;
    }

    inline void FaceCorners(int faceIndex, int corners[4]) const
    {
        int* ptr = faceCornersTable + (faceIndex << 2);
        corners[0] = *ptr++;
        corners[1] = *ptr++;
        corners[2] = *ptr++;
        corners[3] = *ptr;
    }

    inline int NumFaceCorners(int faceIndex) const
    {
        return faceNCornersTable[faceIndex];
    }

};

#endif
