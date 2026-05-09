/* -*- mode: c++ -*- */
#ifndef mgnKMeshProc_h
#define mgnKMeshProc_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCPickProcedure.h>
#include <gmlInstanceGC.h>
#include <bdoTypes.h>

//
// Forward Declarations
//

class gcuScene;
class mgnKMeshCmdObj;

class gdyEditor;
class mgtMeshPart;
class mgtMeshPartArray;

class mgcMeshDataEditor;
class brpDisplayEditor;

class ftrFeatureList;
class ftrEvaluatedRep;
class ftrPrimaryObject;
class gmlGeometricComponent;
class gmlVertexGI;
class gmlCoedgeGI;
class gmlCellGI;
class gmlFaceGI;
class gdyDisplayRep;
class brpHitRecord;

class modCErrorStep;
class modCWarningStep;
class gdyCompositeHitSet;
class gslPoint;
class gslVector;

//
// Class definition
//

class mgnKMeshProc : public modCPickProcedure
{
public:
    // Constructors, Destructor

    mgnKMeshProc();
    virtual ~mgnKMeshProc();

    // Member functions

protected:

    modCErrorStep* errorStep; // 1848, 231
    modCWarningStep* warningStep; // 1856, 232

    enum 
    {
        END_MODE_SEQ_NO = 999,
        mgnK_DetailedMeshReport
    };

    // gcs to be highlighted using the secondary highlight
    gmlListInstanceGC gcsSH; // 1864

    // gcs to be highlighted using the primary highlight
    gmlListInstanceGC gcsH; // 1896

    // Nodes/elements to be highlighted
    gdyCompositeHitSet* failedMeshHits; // 1928, 241
    static bool SetContainsNodes(const gdyCompositeHitSet*);

    // support for changing highlight thickness of failed regions 
    double origHighlightThickness; // 1936, 242
    double origHighlightMarkerSize; // 1944, 243
    int origHighlightMarker; // 1952, 488

    virtual void InstallHook(const omuPrimitive*) = 0;
    virtual void StepTerminatedHook(const modCStep&) = 0;

    void RefreshScene() const;

    gdyEditor* GetEditor() const;
    mgcMeshDataEditor* GetMeshDataEditor() const;
    brpDisplayEditor* GetDisplayEditor() const;

    gcuScene* GetScene() const;
    mgnKMeshCmdObj* GetMeshCmd() const;

    const ftrPrimaryObject* GetPrimaryObject() const;
    bool POIsAssembly() const;

    virtual bool CheckPOAndPostErrors(
        bool needmodifiable = true,
        bool neednative = true
    );

    virtual bool RemoveLockedSelections(
        mgtMeshPartArray& parts, 
        int seqno,
        bool postError = false, 
        bool regionPick = false
    );

    virtual bool RemoveLockedSelections(
        gmlListInstanceGC& gcs, 
        int seqno,
        bool postError = false
    );

    void PostError(const QString& msg, int seq = END_MODE_SEQ_NO);

    void UpdateDisplayTS() const;

    ////////////////////////////////////////
    //
    //  Set of utility methods to query the Primary Object
    //
    bool SinglePartInPO() const;
    bool SingleRegionInPO() const;
    bool POHasBoundaryMesh() const;

    int NumberOfPartsInPO() const;
    int NumberOfRegionsInPO() const;
    int NumberOfGeomSkinsInPO() const;

    mgtMeshPart GetSingleNativePartInPO() const;
    gmlInstanceGC GetSingleRegionInPO() const;


    ////////////////////////////////////////
    //
    //  Set of utility methods to query the PO and GCs
    //
    const ftrFeatureList* GetFeatureList() const;

    const gmlVertexGI* GetVertexGI(const brpHitRecord*) const;
    const gmlCoedgeGI* GetCoedgeGI(const brpHitRecord*) const;
    const gmlFaceGI* GetFaceGI(const brpHitRecord*) const;
    const gmlCellGI* GetCellGI(const brpHitRecord*) const;
    const brpHitRecord* GetBrpHitRecord(gmlInstanceGC) const;

    bool HaveBoundaryMesh(const gmlListInstanceGC& gcs) const;
    bool FullyBoundaryMeshed(const gmlInstanceGC& igc) const;

    void DelMeshesBoundedByEdges(gmlListInstanceGC, bool preservebottomup = true) const;

    void DelMeshesViolatedByPartSeeds(mgtMeshPartArray* partarray) const;

    void DisplaySeeds(bool flag) const;
    void DisplaySeedsInConflict(bool flag) const;

    // if highlight is false it will clear the highlight,
    // if testhighlightthick is true, then the width
    // of the highlighted lines will be modified if needed.
    void HighlightGCs(const gmlListInstanceGC& gcs,
        bool highlight = true,
        int level = 1,
        bool testhighlightthick = false);

    void HighlightFailedNodesAndElems(int hllevel);

    void ClearAllHighlights();

    void DisplayEdgeArrows(int, const brpHitRecord**, bool*, bool = true) const;
    void DisplayEdgeDoubleArrows(int, const brpHitRecord**, bool*, bool = true) const;

    void DisplayArrow(const gslPoint& startpt,
        const gslVector& direction) const;

    void DisplayArrow(const gslPoint& startpt,
        const gslPoint& endpt) const;

    void DisplayAxisAndArrow(const gslPoint& startpt,
        const gslPoint& endpt) const;

    void AppendToHitSet(const gmlListInstanceGC& gcs,
        gdyCompositeHitSet& hits) const;

    bool SingleInstSelected(const brpHitRecord** hits,
        int numhits) const;

    bool PartIsValid(const mgtMeshPart& part) const;

    void GetSelectedEdges(const omuVarrayPtr& omuhits,
        gmlListInstanceGC& coedgelist,
        bool& usePickStepData);


private:

    mutable mgnKMeshCmdObj* meshCmd; // 1960, 245

    void GetSelectedEdgesBits(
        const omuVarrayPtr& omuhits,
        gmlListInstanceGC& coedgelist,
        bool& usePickStepData
    ) const;

    void GetSelectedEdgesBits(
        const omuVarrayPtr& omuhits,
        const uint instid,
        gmlListInstanceGC& coedgelist,
        bool& usePickStepData
    ) const;

    void GetSelectedEdgesGCs(
        const omuVarrayPtr& omuhits,
        gmlListInstanceGC& coedgelist,
        bool& usePickStepData
    ) const;

};

#endif  // #ifdef mgnKMeshProc_h
