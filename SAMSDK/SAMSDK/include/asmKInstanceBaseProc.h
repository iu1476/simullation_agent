/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: asmKInstanceBaseProc.h
// 
// Description:
//


#ifndef asmKInstanceBaseProc_h
#define asmKInstanceBaseProc_h


// Begin Local Includes

#include <asmKAssemblyProc.h>
#include <cowListInt.h>
#include <bdoTypes.h>
#include <gslMapString2ListTransform.h>
// End local includes

//
// Forward Declarations
//
class gdyEditor;
class gdyDisplayRep;
class asoKSceneManager;
class asoFPartInstance;
class ftrFeatureList;
class pslPickStep;
class gslPoint;

class asmKInstanceBaseProc : public asmKAssemblyProc
{
public:
    asmKInstanceBaseProc(asoKSceneManager* s);
    virtual ~asmKInstanceBaseProc();


protected:

    /// Cancel Hook
    virtual void CancelHook(const modCStep& step);

    /// Option Data Hook
    void OptionDataHook(const modCStep& currentStep);

    /// Virtual method that Appends the transform to the input transform 
    // instance number (0,..n)
    virtual void AppendNewTransform(int n, gslMatrix& xform) {};

    /// Execute Pick Instance Step
    pslPickStep* CreatePickInstanceStep(
        const QString& prompt,         /// translated prompt string
        bool allow_suppressed = false,
        bool pick_one = false,
        int nextSeqNum = 1,
        bool allowMeshPick = true,
        bool allowGeometryPick = true,
        bool allowRefGeomPick = true);

    /// Get the instance ids of instances that the user has selected
    /// either by picking or from instance list
    cowListInt GetSelectedInstanceIds(const pslPickStep* instPickStep)const;
    cowListInt NewGetSelectedInstanceIds(const pslPickStep* instPickStep)const;

    
    /// Create the tuple containing instance information required by 
    // the instance list dialog 
    omuPrimTuple GetDialogDataArray(bool allow_suppressed = false,
        bool pick_one = false,
        bool allowGeomPick = true,
        bool allowMeshPick = true);

    /// Highlight/Unhighlight the instances
    void HighlightInstance(const cowListInt& instIds, bool highlight);

    /// Create and add the display representation of part to the input
    /// display rep
    void AddInstanceDisplayData(gdyDisplayRep*,
        int toInstId,
        const ftrFeatureList& fromFlist,
        int fromInstId,
        const gslMatrix& xform)const;

    /// Show/hide the instance in the viewport
    void SetInstanceVisibility(const QString& instName, bool show)const;

    /// Hide selected instances
    void HideSelectedInstances();

    /// reset visibility based on assy display options
    void ResetInstanceVisibility();

    /// Show/hide the selected instances in the viewport
    void SetSelectedInstanceVisibility(bool show)const;

    /// Clear all highlights
    void ClearHighlights();

    /// Create a pick point step
    pslPickStep* CreatePickPointStep(gdyEditor* editor,
        int seqNum,
        const gslPoint& initialPoint,
        bool allowRefGeomPick = true);

    /// Display a preview of all selected instances
    void DisplayNewPosition();

    bool CheckPreReqs(bool allow_suppressed_instances = false);

    int GetNumInstances(bool allow_suppressed_instances = false);

    int GetNumInstancesByType(bool allow_suppressed_instances,
        bdoType inst_type);

    int GetNumMeshedInstances(bool allow_suppressed_instances);
    int GetNumMeshedInstancesByType(bool allow_suppressed_instances,
        bdoType inst_type);

    void SetHighlightLevel(int level) { _highlightLevelDB = level; }

    // following 2 preview related methods are used by patterning procedures
    void DisplayPreview(const gslMapString2ListTransform& transforms);
    void ClearPreview();

    bool CheckInstanceSelection();

    // data members
    pslPickStep* _pickInstanceStep; // 1880, 235
    bool _sel_by_DB; // 1888

    cowListInt _selectedInstIds; // 1896

    gdyDisplayRep* _trans_drep; // 1928, 241

private:
    cowListInt _instIdsDB; // 1936
    cowListInt _highlighted_instIdsDB; // 1968

    int _highlightLevelDB; // 2000, 500

    cowListString tmp_invisibleInstanceNames; // 2008
};

#endif  // #ifdef asmKInstanceBaseProc_h