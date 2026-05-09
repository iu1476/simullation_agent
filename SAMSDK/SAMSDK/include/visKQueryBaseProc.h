/* -*- mode: c++ -*- */
#ifndef visKQueryBaseProc_h
#define visKQueryBaseProc_h
//
// Begin Local Includes
//
#include <visKPickProc.h>
#include <visCEnums.h>
#include <g3dVector.h>
#include <utfResEnum.h>
#include <cowBtreeStringUint.h>
#include <gdyCompositeHit.h>

//
// Forward Declarations
//

class visKSceneControl;
class visKQueryMeshStep;
class odmScalarSet;

//
// Class definition
//
class visKQueryBaseProc : public visKPickProc
{
    friend class visKQueryMeshStep;
public:

    static void PopulateComboCB(void*, cowListString&, int&, QString&, bool&);
    static void UpdateComboCB(void*, int);

    static void ResetQueryFieldCB(void*);

protected:
    visKQueryBaseProc(resOutputPositionEnm = res_UNDEFINED_POSITION);
    virtual ~visKQueryBaseProc() = 0;

    bool UseDeformedShape(const visKSceneControl* control);

    void GetPartInstId(int&);
    void GetPartInstName(QString&);
    unsigned int GetMeshNodeId(int, int);
    int GetMeshElementId(int, int);
    int GetUserNodeLabel(int, int);

    void SetDefMenuOpt(int partId);

    bool GetNodeData(
        QString& layerName,
        int partId,
        unsigned int nodeId,
        bool& extractDefInfo,
        g3dVector& scaleFactors,
        QString& partInstLabel,
        int& userNodeId,
        g3dVector& baseCoord,
        g3dVector& rawDefCoord,
        g3dVector& scaleDefCoord,
        g3dVector& displacement);

    QString VerboseNodeInfo(
        QString& layerName,
        const QString& partInstLabel,
        int userNodeId,
        resCoordSystemEnm coordSystem,
        const g3dVector& baseCoord,
        bool useDeformedInfo,
        const g3dVector& rawDefCoord,
        const g3dVector& scaleDefCoord,
        const g3dVector& displacement,
        const g3dVector& scaleFactors);

    void VerboseElementInfo(
        int partIt,
        unsigned int meshElemId,
        QString& exp,
        int& usrLbl);

    virtual void VerboseMeshInfo(int pId,
        unsigned int idx,
        const QString& pname,
        unsigned int lbl);
    virtual void VerboseMeshInfo(const gdyCompositeHitSet* hitSet);
    virtual void VerboseMeshInfo(gdyCompHitType type,
        const QString& name);
    virtual void VerboseMeshInfo(const QString& name);

    void Highlight(gdyCompHitType hitType,
        int partId1 = -1,
        int meshEntityId1 = -1,
        int partId2 = -1,
        int meshEntityId2 = -1,
        int partId3 = -1,
        int meshEntityId3 = -1);

private:
    cowListString partInstNameList; // 1872
    cowBtreeStringUint partInstNameMap; // 1904
    bool fieldResAvail; // 1920
    resOutputPositionEnm outputPos; // 1924, 481

    static int defMenuOpt;
};

#endif  // #ifdef visKQueryBaseProc_h