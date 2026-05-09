/* -*- mode: c++ -*- */
#ifndef mgnGMeshGui_h
#define mgnGMeshGui_h

//
// Includes
//


// Begin local includes


#include <SAMModuleGui.h>

#include <mgnGMeshGuiDataBucket.h>
#include <mmgGRemoteModeInstaller.h>
#include <mmgGModeInstaller.h>
#include <mgnGModeFactory.h>
#include <omuPrimType.h>

/*
#include <mgnGRemeshingRuleRepository.h>
*/
//
// Forward declarations
//

class AFXFlyoutButton;
class AFXFlyoutItem;
class SAMMenu;
class AFXToolboxGroup;
class FXPopup;
class gfwExplorerFragment;
class gslPoint;
class mgnGAdaptiveRemeshEditorForm;
class mgnGConstraintsForm;
class mgnGCreateBottomUpMeshForm;
class mgnGElemTypeForm;
class mgnGGlobalNumberCtrlForm;
class mgnGGlobalCompatibleWarningForm;
class mgnGMeshControlsForm;
class mgnGPartConstraintsForm;
class mgnGPartSeedsForm;
class mgnGPreviewMeshTipForm;
class mgnGPreviewTetMeshTipForm;
class mgnGEdgeSeedsForm;
class mgnGEdgeSeedsTipForm;
class mgnGUnmeshableWarningForm;
class qreGVerifyForm;

//
// Class definition
//

class mgnGMeshGui : public SAMModuleGui
{
    Q_OBJECT

public:

    // Constructor and destructor:
    mgnGMeshGui();
    ~mgnGMeshGui();

private:

    // Copy constructor and assignment operator
    mgnGMeshGui(const mgnGMeshGui&);
    mgnGMeshGui& operator=(const mgnGMeshGui&);

public:

    static mgnGMeshGui* Module();
    mgnGMeshGuiDataBucket* DataBucket();

    /* todo
    mgnGRemeshingRuleRepository* RemeshingRuleRepository() const
    {
        return remeshingRuleRepository;
    }
    int onCmdManualAdaptiveRemesh(FXObject*, FXSelector, void*);
    int onUpdManualAdaptiveRemesh(FXObject*, FXSelector, void*);
    */
protected:

    /// Activates modes when switching into derived module.
    virtual void activate();

    /// Deactivates modes when switching out of derived module.
    virtual void deactivate();

    virtual void doCustomTasks();

    /// Creates the module's menu items.
    virtual void createMenuItems();

    /// Creates the module's toolbox.
    virtual void createToolboxItems();

private:

    // Proxy callback when the viewport context changes
    static void contextChangedCB(
        void* clientPtr,   // Ptr set when registering CB with proxy.
        bool dataIsValid    // Flag indicating if proxy's data is valid.
    );

    void setPrimaryObjectType(omuObjectToDisplayTypeEnm t);

private:

    // Static member:

    static mgnGMeshGui* theModule;  // the sole object of this class
    static void contextCB(void* clientPtr, bool dataIsValid);
    void UpdateGuiOnModelChange(const QString newModelName);

    QString currentModelName; // 384, 48; 392, 49
    
    mgnGMeshGuiDataBucket dataBucket; // 400
    /*
    // Forms
    qreGVerifyForm* verifyForm;
    mgnGPreviewMeshTipForm* previewMeshTipForm;
    mgnGPreviewTetMeshTipForm* previewTetMeshTipForm;
    mgnGElemTypeForm* elemTypeForm;
    mgnGGlobalNumberCtrlForm* globalNumberCtrlForm;
    mgnGMeshControlsForm* meshControlsForm;
    mgnGConstraintsForm* constraintsForm;
    mgnGPartConstraintsForm* partConstraintsForm;
    mgnGPartSeedsForm* partSeedsForm;
    mgnGEdgeSeedsForm* edgeSeedsForm;
    mgnGEdgeSeedsTipForm* edgeSeedsTipForm;
    mgnGUnmeshableWarningForm* unmeshableWarningForm;
    mgnGGlobalCompatibleWarningForm* globalCompatibleWarningForm;
    mgnGAdaptiveRemeshEditorForm* adaptiveMeshForm;
    mgnGCreateBottomUpMeshForm* createBottomUpMeshForm;


    // Procedures
    mmgGRemoteModeInstaller       FeatInfoJModeInstaller;
    mmgGRemoteModeInstaller       FeatSuppJModeInstaller;

    // View Manipulation pointer
    mgnGModeFactory mgnFactory;

    //
    // new procedures after usability testing
    //
    mmgGRemoteModeInstaller
        EdgeByNoGModeInstaller,
        EdgeBySzGModeInstaller,
        EdgeBiasGModeInstaller,
        EdgeSeedGModeInstaller,
        DeleteSeedsGModeInstaller,
        DeletePartSeedsGModeInstaller,
        PartSeedGModeInstaller,
        MeshAttrGModeInstaller,
        MeshControlsModeInstaller,
        MeshElementTypeModeInstaller,
        MeshGlobalNumberCtrlModeInstaller,
        CreatePrtMeshGModeInstaller,
        CreateRegionMeshGModeInstaller,
        DeletePrtMeshGModeInstaller,
        DeleteRegionMeshGModeInstaller,
        VerifyGModeInstaller,
        QueryRegionMeshGModeInstaller,
        QueryMassPropGModeInstaller,
        CreateOrphanModeInstaller,
        CreateBottomUpMeshInstaller,
        CaptureAssocGModeInstaller,
        AssemblyCheckModeInstaller;
    */
    SAMMenu* seedPane;
    SAMMenu* meshPane;
    /*
    AFXMenuTitle* adaptTitle;
    SAMMenuCommand* seedPartCmd, * delPartSeedCmd;
    SAMMenuCommand* meshPartCmd, * delPartMeshCmd;

    FXPopup* popUpSeedPart, * popUpSeedEdge, * popUpMesh, * popUpRemeshing, * popUpBottomUp;
    AFXFlyoutButton* seedPartFlyBtn, * seedEdgeFlyBtn, * meshFlyBtn, * adaptivityFlyBtn, * bottomUpFlyBtn;
    AFXFlyoutItem* seedPartItm, * delPartSeedItm;
    AFXFlyoutItem* meshPartItm, * delPartMeshItm;
    AFXFlyoutItem* createBottomUpMeshItm, * captureAssociativityItm;
    AFXToolboxGroup* adaptivityGroup, * adaptivitySeparatorGroup;
    */

    omuObjectToDisplayTypeEnm currentType; // 6784, 1696
    /*
    gfwExplorerFragment* instanceMeshFragment, * partMeshFragment;

    // Adaptive Remeshing GUI
    mmgGRemoteModeInstaller manualRemeshInstaller;
    mgnGRemeshingRuleRepository* remeshingRuleRepository;
    */
};


//
// Inline methods
//

inline mgnGMeshGui* mgnGMeshGui::Module()
{
    return (theModule);
}

inline mgnGMeshGuiDataBucket* mgnGMeshGui::DataBucket()
{
    return (&dataBucket);
}

#endif  // #ifdef mgnGMeshGui_h