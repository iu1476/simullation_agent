/* -*- mode: c++ -*- */
#ifndef bmgEdgeList_h
#define bmgEdgeList_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <bmeTypes.h>
#include <bmeFEMEdgeList.h>

//
// SECTION: Forward declarations
//
class bmeMesh;
class bmgFaceList;
class g3dVector;

//
// SECTION: Class definition for bmgEdgeList
//

class bmgEdgeList
{
public:
    static bmgEdgeList* ConstructObject(const bmeMesh& m,
        const bmgFaceList* f,
        const bmeFEMEdgeList* edlist,
        float  angleInDegrees,
        bool track_surfaces);
    virtual  ~bmgEdgeList();

    const bmeFEMEdgeList* ExternalEdgeList() const { return  extEdgeList; }
    const bmeFEMEdgeList* OrphanEdgeList() const { return  orphEdgeList; }
    const bmeFEMEdgeList* FeatureEdgeList() const { return  featEdgeList; }

    int  NumEdges()        const { return numEdges; }
    int  NumOrphanEdges()  const { return numOrphanEdges; }
    int  NumFeatureEdges() const { return numFeatureEdges; }

    bool  ClassHasAssocSurface(int classIndex) const {
        return  classSurfList ?
            classSurfList->GetBit(classIndex) :
            false;
    }

    bool  EdgeHasAssocSurface(int elemIndex, int faceIndex,
        int edgeIndex) const
    {
        return surfEdgeList ?
            surfEdgeList->GetEdge(elemIndex, faceIndex, edgeIndex) :
            false;
    }

private:
    bmgEdgeList(
        const bmeMesh& m,
        float angleInDegrees,
        bool track_surfaces
    );

    void ConstructData(
        const bmgFaceList* f,
        const bmeFEMEdgeList* edlist
    );

    bmeFEMEdgeList* extEdgeList; // 8, 1
    bmeFEMEdgeList* orphEdgeList; // 16, 2
    bmeFEMEdgeList* featEdgeList; // 24, 3
    bmeFEMEdgeList* surfEdgeList; // 32, 4
    bool trackSurfaces; // 40

    omiBlkBitVect* classSurfList; // 48, 6

    int  numEdges; // 56, 14
    int  numOrphanEdges; // 60, 15
    int  numFeatureEdges; // 64, 16

    const bmeMesh& mesh; // 72, 9

    // Set tolerance for adjacent face normals to be cos(angle in  deg)**2
    float angleInDegrees; // 80, 20
    float featureEdgeTolerance; // 84, 21

    int CompareNormals(
        const g3dVector& normal_1,
        const g3dVector& normal_2
    ) const;

};

#endif // bmgEdgeList_h