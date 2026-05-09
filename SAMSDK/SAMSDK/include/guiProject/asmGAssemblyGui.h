/* -*- mode: c++ -*- */
#ifndef asmGAssemblyGui_h
#define asmGAssemblyGui_h

// File Name: asmGAssemblyGui.h

// Begin local includes

#include <SAMModuleGui.h>
#include <mmgGRemoteModeInstaller.h>

// Forward Declarations

class SAMMenu;
class dgtGDMReplyHandler;
class omuPrimitive;
class asmGPartListProxy;
class asmGBooleanForm;
class asmGPartListForm;
class asmGReplacePartListForm;
class asmGLinearPatternForm;
class asmGRadialPatternForm;
class asmGImportAssemblyForm;
class asmGCadConnectionForm;
class prtGCadParameterForm;
class asmGLinkInstancesForm;
class asmGImportNastranForm;
class asmGImportNastranMessageForm;
class asmGImportNastranLogForm;
class asmGImportAnsysMessageForm;
class asmGImportAnsysLogForm;
class asmGOverwriteWarningForm;

class asmGCreateInstanceForm;
class asmGTranslateInstanceForm;
class asmGRotateInstanceForm;
class asmGDeleteInstanceForm;


class asmGAssemblyGui : public SAMModuleGui
{

    Q_OBJECT
public:
    // Constructor and destructor:
    asmGAssemblyGui();
    ~asmGAssemblyGui();

private:

    // Copy constructor and assignment operator with no definitions:
    asmGAssemblyGui(const asmGAssemblyGui&);
    asmGAssemblyGui& operator=(const asmGAssemblyGui&);

public:
    // Interface for access to the sole object of this class:
    static asmGAssemblyGui* Module();
	void createToolbarItems();

protected:

    /// Activates modes when switching into derived module.
    virtual void activate();

    /// Deactivates modes when switching out of derived module.
    virtual void deactivate();

    virtual void doCustomTasks();

private:
    // Methods for initializing all module GUI actions and for creating data
    // for the module GUI in various components:

    /// Creates the module's menu items.
    void createMenuItems();

    /// Creates the module's toolbox.
    void createToolboxItems();


    void SetCurrentItem(const QString& name) { currentItemName = name; }

    QString CurrentItemName() const { return currentItemName; }

    static void CreateInstanceModeInstallCB(void*, void*, omuPrimitive*&);
    
    void onAssemblyCheckTerminated();
    static void AssemblyCheckModeTerminateCB(void* self, void* installer);
    static void contextCB(void* clientPtr, bool dataIsValid);
    void UpdateGuiOnModelChange(const QString newModelName);

private slots:
	void onCmdCreateInstance(bool);
	void translateInstanceUi();
	void rotateInstanceUi();
	void deleteInstanceUi();

	void onCmdTranslate();
	void onCmdRotate();

private:
    // Members for GUI actions (to be replaced by forms and procedures):
    // Instance menu mode installers
    mmgGRemoteModeInstaller create_instance_installer; // 384
    mmgGRemoteModeInstaller linear_pattern_installer; // 592
    mmgGRemoteModeInstaller radial_pattern_installer; // 800
    mmgGRemoteModeInstaller translate_instance_installer; // 1008
    mmgGRemoteModeInstaller rotate_instance_installer; // 1216
    mmgGRemoteModeInstaller edit_instance_installer; // 1424
    mmgGRemoteModeInstaller convert_constraints_installer; // 1632
    mmgGRemoteModeInstaller boolean_installer; // 1840

    // Constraint menu mode installers
    /* todo
    mmgGRemoteModeInstaller contact_instance_installer;
    mmgGRemoteModeInstaller parallel_edge_installer;
    mmgGRemoteModeInstaller offset_edge_installer;
    mmgGRemoteModeInstaller coincide_edge_installer;
    mmgGRemoteModeInstaller parallel_face_installer;
    mmgGRemoteModeInstaller offset_face_installer;
    mmgGRemoteModeInstaller coaxial_face_installer;
    mmgGRemoteModeInstaller parallel_csys_installer;
    mmgGRemoteModeInstaller coincident_point_installer;
    */
    // shape menu mode installer
    // mmgGRemoteModeInstaller polyline_shape_installer;
    // mmgGRemoteModeInstaller RemoveWire_shape_installer;
    // Procedure that gets installed upon entering the module
    mmgGRemoteModeInstaller assemblyCheckModeInstaller; // 3920
    
    // Mode factory
private:
    SAMMenu* instancePane;
    SAMMenu* constraintPane;

    /*todo
    FXPopup *pupInstance;
    */
    // Static member:
    static asmGAssemblyGui* theModule;  // the sole object of this class
    QString currentItemName; // 4152, 519; 4160, 520;
    QString currentModelName; // 4168, 521; 4176, 522

    asmGPartListProxy* partListProxy; // 4184, 523

    // dialogs
    asmGBooleanForm* booleanForm;
    asmGPartListForm* partListForm; // 4200, 525
    asmGReplacePartListForm* replacePartListForm; // 4208, 526
    asmGLinearPatternForm* linearPatternForm; // 4216, 527
    asmGRadialPatternForm* radialPatternForm;

    asmGImportAssemblyForm* importAsmForm;
    asmGCadConnectionForm* cadConnectionForm;
    prtGCadParameterForm* cadParameterForm;
    asmGLinkInstancesForm* linkInstancesForm;
    asmGImportNastranForm* importNastranForm;
    asmGImportNastranMessageForm* importNastranMsgForm;
    asmGImportNastranLogForm* importNastranLogForm;
    asmGImportAnsysMessageForm* importAnsysMsgForm;
    asmGImportAnsysLogForm* importAnsysLogForm;
    asmGOverwriteWarningForm* overwriteWarningForm;
	asmGTranslateInstanceForm* translateInstanceForm;
	asmGRotateInstanceForm* rotateInstanceForm;
	asmGDeleteInstanceForm* deleteInstanceForm;

    dgtGDMReplyHandler* replyHandler;
};



#endif  // #ifdef asmGAssemblyGui_h