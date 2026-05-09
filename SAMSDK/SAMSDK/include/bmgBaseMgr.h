#ifndef bmgBaseMgr_h
#define bmgBaseMgr_h

//Begin Local Includes
#include <utiCoordCont3D.h>
#include <g3dGeomUtils.h>

//Forward declarations
class shpShape;
class bmeMesh;
class bmeFEMElemList;
class odmInstance;
class bmgCutField;
class bmgDisplayMeshDelta;
//Class decalaration

class bmgBaseMgr
{
public:
    inline void SetNodeCoords(
        const utiCoordArray3D* coords,
        const utiCoordArray3D* caxaCoords,
        const utiCoordArray3D* deformation,
        float* sc
    );
    inline void SetCutData(const bmgCutField* cutF, float refVal, bool drawAbove);

    void SetStatusSet(const bmeFEMElemList* stat_set) { statusSet = stat_set; }
    virtual ~bmgBaseMgr() {};

protected:
    
    bmgBaseMgr();
    void InitializeMgr(const odmInstance* ptr);
    const g3dStorage& GetNodeCoord(int nodeIdx, bool useCaxa, bool useDelta = false);

    const odmInstance* instance; // 8, 1
    const bmeMesh* meshObj; // 16, 2
    const utiCoordArray3D* baseCoords; // 24, 3
    const utiCoordArray3D* caxaCoords; // 32, 4
    const utiCoordArray3D* nodeDeformation; // 40, 5
    float scale[3]; // 48, 12; 52, 13; 56, 14
    g3dStorage scopedNodeData; // 64, 8; 72, 9; 80, 10
    float cutValue; // 88, 22
    const bmgCutField* cutField; // 96, 12
    const bmeFEMElemList* statusSet; // 104, 13
    bool drawAbove; // 112
    bmgDisplayMeshDelta* displayMeshDelta; // 120, 15
    g3dPoint* point; // 128, 16
};


void bmgBaseMgr::SetNodeCoords(
    const utiCoordArray3D* bc,
    const utiCoordArray3D* cc,
    const utiCoordArray3D* deformation,
    float* sc
)
{
    baseCoords = bc;
    caxaCoords = cc;
    if (deformation)
    {
        nodeDeformation = deformation;
        scale[0] = sc[0];
        scale[1] = sc[1];
        scale[2] = sc[2];
    }
}

void bmgBaseMgr::SetCutData(const bmgCutField* cutF, float refVal, bool above)
{
    cutValue = refVal;
    cutField = cutF;
    drawAbove = above;
}

#endif
