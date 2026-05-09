/* -*- mode: c++ -*- */
#ifndef visKMeshPickProc_h
#define visKMeshPickProc_h

//
// Begin Local Includes
//
#include <modCPickProcedure.h>
#include <omuVarrayPtr.h>
//
// Constants
//
class modCStep;
class modCIntStep;
class modCFloatStep;
class modCChoiceMenuStep;
class modCWarningStep;
class modCDialogStep;

class ftrFeature;
class ftrFeatureList;
class ftrEvaluatedRep;
class ftrPrimaryObject;

class pslPickStep;

class gdyDisplayRep;
class gdyEditor;
class gdyCompositeHitSet;
class gdyHitRecord;
class bmgMeshEditor;
class bmeMesh;
class rgnKSelectRegionStep;

//
// Class definition
//

class visKMeshPickProc : public modCPickProcedure
{
public:
    // Constructors, Destructor
    visKMeshPickProc();
    virtual ~visKMeshPickProc();

protected:
    void InstallHook(const omuPrimitive*) = 0;
    void StepTerminatedHook(const modCStep&) = 0;
    void ExecErrorStep(const QString&, int, bool is_modal = true);

    bool CheckPOAndPostErrors(int errorSeq, bool allowNative = false, bool allowLW = false);
    bool CheckMeshSelections(const gdyCompositeHitSet*, int errorSeq, bool allowLW = false);
    bool CheckMeshSelections(const gdyHitRecord*, int errorSeq, bool allowLW = false);

    void CheckAttachmentsAndPostWarning(int iSeqId);

    bool CheckMultipleLWInstances(const gdyCompositeHitSet* hs, int seq);
    void UpdateMultipleLWInstancesStatus();

    bool CsysIsAvailable();
    void RefreshClassData();
    bmgMeshEditor* GetMeshEditor() const;
    void RefreshScene() const;
    const bmeMesh* GetPartMesh() const;

    const ftrPrimaryObject* GetPrimaryObject() const;
    bool PrimaryObjIsAssembly() const;
    bool PrimaryObjIsPart() const;

    void DrawNodes(bool flag, bool onlyNativeInAssy = true) const;
    const gdyDisplayRep* GetDisplayRepresentation();
    gdyEditor* GetGdyEditor() const;
    void UpdateDisplayTS() const;
    void GetAssyMeshIds(cowListInt&, bool deformable_meshes_only = false) const;

    void SetElemIdsFromSelectionList(rgnKSelectRegionStep*, cowListInt*&, bool sampleElementsOnly = true);
    void SetNodeIdsFromSelectionList(rgnKSelectRegionStep*, cowListInt*&);

    // FeatureList  etc.
    const ftrPrimaryObject* primObj; // 1848, 231
    const ftrFeatureList* flist; // 1856, 232 
    bool projectToGeom; // 1864
    modCWarningStep* m_pWarningStep; // 1872, 234
    bool m_HasAttachments; // 1880
    modCDialogStep* _dontWarnAgainStep; // 1888, 236

};

#endif  // #ifdef visKMeshPickProc_h