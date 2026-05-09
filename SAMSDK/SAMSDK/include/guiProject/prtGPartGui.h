#ifndef prtGPartGui_h
#define prtGPartGui_h
// Begin local includes

#include <SAMModuleGui.h>
#include <mmgGModeInstaller.h>
#include <mmgGRemoteModeInstaller.h>
#include <prtGPartRepository.h>
//#include <prtGShapeRepository.h>
#include <cowListString.h>


class SAMFlyoutButton;
class SAMMenu;
class SAMToolbarGroup;
class FXPopup;
class prtGModeFactory;
class prtGPartCreateDB;
class prtGPartCreateForm;
class prtGPartExistsWarningForm;
class rgnGPartSetsProxy;
class prtGExtrudeFeatureForm;
class prtGSweepFtrForm;
class prtGRevolveFeatureForm;
class prtGLoftFeatureForm;
class prtGImportAcisForm;
class prtGImportIgesForm;
class prtGImportVdaForm;
class prtGImportCatiaForm;
class prtGImportParasolidForm;
class prtGImportProEForm;
class prtGImportEnfForm;
class prtGImportStepForm;
class prtGImportOdbForm;
class prtGImportSktIgesForm;
class prtGSelectItemForm;
class prtGRepairGeomForm;
class prtGCadParameterForm;
class modGDontShowAgainWarningForm;
class gfwExplorerFragment;
class dgtGDMReplyHandler;

class prtGShellRectangleForm;
class prtGShellRectangleHoleForm;
class prtGShellCylinderForm;
class prtGShellSphereForm;
class prtGShellStffenedPlateForm;
class prtGShellStiffenedPlateForm;
class prtGSolidCuboidForm;

class prtGSolidCuboidForm;
class prtGPararMatricAircraftForm;
class prtGPararMatricShipForm;
class prtGCopyPartFromSetForm;


//class prtGShapeRepository;


class prtGPartGui : public SAMModuleGui
{
    Q_OBJECT
private:
    // Friend class:
    // HACK - to allow unstippling of module icons fromthe create part dialog
    friend class prtGPartCreateDB;
    // Copy constructor and operators with no definitions:

private:
    prtGPartGui(const prtGPartGui&);
    prtGPartGui& operator=(const prtGPartGui&);
    //
    // Static member: the sole object of this class
    //
    static prtGPartGui* theModule;

    //
    // the part module mode factory
    //
    prtGModeFactory* prtModeFactory; // 384, 48

    prtGPartCreateForm* partCreateForm; // 392, 49
	prtGCopyPartFromSetForm* copyPartFromSetForm;

protected:

    /// Activates modes when switching into derived module.
    virtual void activate();

    /// Deactivates modes when switching out of derived module.
    virtual void deactivate();

public:

    //
    // Constructor and destructor:
    //
    prtGPartGui();
    ~prtGPartGui();

    //
    // Interface for access to the sole object of this class:
    //
    static prtGPartGui* Module();

    //
    //Interface for data access
    //
    prtGModeFactory* PrtModeFactory() { return prtModeFactory; }
    //
    // Add an interface to return the sketch repository from the gui
    // data
    //
    //
    // stipple and unstipple toplevel Tools/Sketch Mode Installers
    //
    static void ToolboxDoStippling();

    /// Creates the module's menu items.
    void createMenuItems();

    /// Creates the module's toolbox.
    void createToolboxItems();

    /// Creates the module's management objects.
    void createManagementFunctions();


    virtual void doCustomTasks();

    //
    // Interface to return part repository and management functions.
    //
    prtGPartRepository* PartRepository() const { return partRepository; }
    static void contextCB(void* clientPtr, bool dataIsValid);

private:
    void UpdateGuiOnModelChange(const QString newModelName);
    
private slots:
	void shellRectangleUi();
	void shellRectangleHoleUi();
	void shellCylinderUi();
	void shellSphereUi();
    void shellStiffenedPlateUi();
	void solidCuboidUi();

	void CopyPartFromSet();

private:
    QString currentModelName; // 400, 50; 408, 51
    //
    // Mode Installers for remote procedures (sketched features)
    //
    /*todo
    mmgGRemoteModeInstaller       SolidExtrudeModeInstaller;
    mmgGRemoteModeInstaller       SolidRevolveModeInstaller;
    mmgGRemoteModeInstaller       SolidSweepModeInstaller;
    mmgGRemoteModeInstaller       ShellExtrudeModeInstaller;
    mmgGRemoteModeInstaller       ShellRevolveModeInstaller;
    mmgGRemoteModeInstaller       ShellPlaneModeInstaller;
    mmgGRemoteModeInstaller       ShellSweepModeInstaller;
    mmgGRemoteModeInstaller       WireSketchModeInstaller;
    mmgGRemoteModeInstaller       CutExtrudeModeInstaller;
    mmgGRemoteModeInstaller       CutRevolveModeInstaller;
    mmgGRemoteModeInstaller       CutSweepModeInstaller;

    //  Mode Installers for remote procedures (non-sketched features)
    mmgGRemoteModeInstaller       CutHoleModeInstaller;
    mmgGRemoteModeInstaller       Wire2ptsModeInstaller;
    mmgGRemoteModeInstaller       WireSplineModeInstaller;
    mmgGRemoteModeInstaller       FilletWireModeInstaller;
    mmgGRemoteModeInstaller       BlendRoundModeInstaller;
    mmgGRemoteModeInstaller       BlendChamferModeInstaller;
    mmgGRemoteModeInstaller       ShellHollowModeInstaller;
    mmgGRemoteModeInstaller       SolidLoftModeInstaller;
    mmgGRemoteModeInstaller       SolidFromShellModeInstaller;
    mmgGRemoteModeInstaller       ShellLoftModeInstaller;
    mmgGRemoteModeInstaller       CutLoftModeInstaller;

    mmgGRemoteModeInstaller       ShadeModeInstaller;
    mmgGRemoteModeInstaller       DebugModeInstaller;

    SAMMenuCascade* shellCsd, * wireCsd;
    */
    SAMMenu* partPane; // 5840, 730
    SAMMenu* shapePane;
    SAMMenu* shapeSolidPane;
    SAMMenu* shapeShellPane;
	SAMMenu* pararMatricPane;
    SAMMenu* shapeCutPane;
    SAMMenu* shapeWirePane;
    SAMMenu* shapeBlendPane;
    SAMToolboxGroup* partGroup;
    FXPopup* pupSolid;
    FXPopup* pupShell;
    FXPopup* pupWire;
    FXPopup* pupCut;
    FXPopup* pupBlend;
    SAMFlyoutButton* createShellFlyBtn, * createWireFlyBtn;

    prtGExtrudeFeatureForm* extrudeFeatureForm;
    prtGSweepFtrForm* sweepFeatureForm;
    prtGRevolveFeatureForm* revolveFeatureForm;
    prtGLoftFeatureForm* loftFeatureForm;
    prtGImportAcisForm* importAcisForm;
    prtGImportIgesForm* importIgesForm;
    prtGImportVdaForm* importVdaForm;
    prtGImportCatiaForm* importCatiaForm;
    prtGImportParasolidForm* importParasolidForm;
    prtGImportProEForm* importProEForm;
    prtGImportEnfForm* importEnfForm;
    prtGImportStepForm* importStepForm;
    prtGImportOdbForm* importOdbForm;
    prtGImportSktIgesForm* importSktIgesForm;
    prtGSelectItemForm* selectItemForm;
    prtGRepairGeomForm* repairGeomForm;
    prtGCadParameterForm* cadParameterForm;
    modGDontShowAgainWarningForm* warnForm;
    prtGPartExistsWarningForm* partExistsWarningForm;

	//shell
	prtGShellRectangleForm*				shellRectangleForm;
	prtGShellRectangleHoleForm*			shellRectangleHoleForm;
	prtGShellCylinderForm*				shellCylinderForm;
	prtGShellSphereForm*				shellSphereForm;
    prtGShellStiffenedPlateForm*        shellStiffenedPlateForm;

	//solid
	prtGSolidCuboidForm*				solidCuboidForm;


    prtGPartRepository* partRepository; // 6136, 767


    rgnGPartSetsProxy* setsProxy; // 6144, 768

    gfwExplorerFragment* partsBranches; // 6152, 769

    dgtGDMReplyHandler* replyHandler;
};

//
// Inline methods
//

inline prtGPartGui* prtGPartGui::Module()
{
    return (theModule);
}

#endif  // #ifdef prtGPartGui_h