#ifndef visKDisplayGroupInstanceh
#define visKDisplayGroupInstanceh

//Begin local includes
#include <utlBtreeInt2Int.h>
#include <utlBtreeInt2Ptr.h>
#include <dgtKDisplayGroupInstance.h>

//Forward Declarations
class gdrRenderer;
class visKPDOHolder;
class visKSceneControl;
class bmeFEMElemList;
class bmeFEMFaceList;


// Class definition
class visKDisplayGroupInstance : public dgtKDisplayGroupInstance
{
public:
    visKDisplayGroupInstance(
        int id,
        dgbKDisplayGroup* displayGroup,
        visKSceneControl* scenecont,
        const odmModel* model,
        float featureAngle,
        dgbKDisplayGroupInstanceCat* dgInstCat
    );

    ~visKDisplayGroupInstance();

    void UpdatePDOs();
    void SetElementsForPlyBased(const utlBtreeInt2Ptr&);
    void ClearPDOs();

    void UpdateDatumBits(dgbKDisplayGroup*, const QString&, bool);

    void UpdateEdges();

    void Paint(gdrRenderer& painter);
    void Draft(gdrRenderer& drafter);
    void FinalizeDisplay(gdrRenderer&);

    void SketchNodeHighlights(gdrRenderer& sketcher,
        int partId,
        int nodeId) const;
    void SketchElementHighlights(gdrRenderer& sketcher,
        int partId,
        int classId,
        int elemId) const;

    virtual bool UpdateDisplay(bool skipWarnings = false);

    const bmeFEMElemList& ElementList(int partId) const;
    void GetPickElements(int partId, bmeFEMElemList& elemList) const;
    void GetFaces(int partId, bmeFEMFaceList& faceList) const;
    bool HasDisplayBody() const;
    int RegularInstanceId(int partId, bool isSector) const;

private:
    int numPDOs; // 1888, 472
    visKSceneControl* sceneControl; // 1896, 237
    visKPDOHolder** pdoHolderArray;  // 1904, 238 Holder for each PartInstance
    utlBtreeInt2Int pdoPidMap; // 1912, 239
};

#endif //visKDisplayGroupInstanceh
