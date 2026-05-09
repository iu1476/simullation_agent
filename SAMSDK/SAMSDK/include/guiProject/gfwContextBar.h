/* -*- mode: c++ -*- */
#ifndef gfwContextBar_h
#define gfwContextBar_h

// Begin local includes

#include <cmdGCommandDoneCB.h>
#include <cowListString.h>
#include <mmgGRemoteModeInstaller.h>
#include <omnSimpleCallback.h>
#include <sesGVpContext.h>
#include <QWidget>

// Forward declarations
class gfwContextSwitchModule;
class gfwPartReposProxy;
class gfwSketchReposProxy;
class gfwStepContainerProxy;
class sesGModelContainerProxy;
class sesGOdbDictProxy;
class SAMComboBox;
class gfwContextBarModelCmdCB;
class sesGAssemblyDisplayProxy;
class QHBoxLayout;
class QLabel;
class QRadioButton;

/**
 *  This class is responsible for constructing the components of the context bar.
 *  The contents will change depending on the current module.
 *  It will always contain:
 *    a combo box with the modules available.
 *
 *  When in a part related module it will also contain:
 *    a combo box with the models available,
 *    a combo box with the parts available.
 *
 *  When in an assembly related module it will also contain:
 *    a combo box with the models available,
 *    a combo box with the steps available.
 *
 *  When in the Mesh module it will also contain:
 *    a combo box with the models available,
 *    a combo box with the parts available + assembly.
 *
 *  When in the visualization module it will also contain:
 *    a combo box with the odbs available.
 *
 *  When in the sketch module it will also contain:
 *    a combo box with the models available,
 *    a combo box with the sketches available.
 *
 *  The user can change context by manipulating the combo boxes.
 *  Context changes due to commands are reflected in the combo boxes.
 */


class gfwContextBar : public QWidget
{
    Q_OBJECT
    // Required for cancelling all modes whenever user selects a
    // widget from the context bar
    typedef omnSimpleCallback<gfwContextBar> gfwCancelModesCB;
    typedef omnSimpleCallback<gfwContextBar> noCmdsCB;
    friend class gfwContextSwitchModule;
    friend class gfwShortcutContextSwitcher;
    friend class mduGSwitchModuleProcessor;
    friend class gfwContextBarModelCmdCB;

public:
    /// Constructor.
    
    ///< List of available modules.
    gfwContextBar(const cowListString& moduleList);

    /// Destructor.
    ~gfwContextBar();

    /// Returns a reference to the singleton instance.
    static gfwContextBar& getInstance();

    /// Return default height
    int getDefaultHeight();

    /// Sets the current step and displays it in the step combo.
    void setCurrentStep();

    /*todo
    /// Sets the data and cb used  when terminating sketch edit
    void setSketchComboTarget(FXObject* tgt, FXSelector msgID);
    */

    /// Sets the current model and then displays it in the model combo.
    void setCurrentModel(QString modelName = QString(), bool cancelModes = false);

    /// Appends to the command list to prevent command while in command problems.

    ///< Command to be appended.
    void appendCmd(const QString& cmd)
    {
        commandList.Append(cmd);
    }

    /// Method to set openMdb indicator.
    void setOpenMdbFlag(bool val) { inOpenMdb = val; }

    void create();

    /// Sends a close odb command and if necessary resets the odb to the first remaining one.
    void sendODBCloseCommand(
        QString cmd, 			///< Command to be sent as part of close operation.
        const cowListString& odbFileNames	///< List of odbs to be closed.
    );

    void notifyOdbChanged(bool);


    /// Returns path to the object that should be displayed by default
    /// in the current module, when the given model name is set as the
    /// current model (empty modelName means the current model name).
    QString getObjectToDisplay(QString modelName = QString());

    /// Set the current module and display it in the module combo box.
    void setCurrentModule();

	void checkAndSetPartComboIndex();
	/*static gfwContextBar* getContextBarInstance() {
		return theContextBar;
	}*/


public slots:

   

    /** @name For Internal Use Only */
    //@{
   
    /// Message handler for changing module.
    void onCmdSwitchModule(int index);

    /// Message handler for changing model.
    void onCmdSwitchModel(int index);
    
    /// Message handler for changing part.
    void onCmdSwitchPart(int index);
    /*
    /// Message handler for toggling part/assy display.
    int i_onCmdSwitchPartAssy(FXObject*, FXSelector, void*);
    */
    /// Message handler for changing step.
    void onCmdSwitchStep(int index);
    
    /// Message handler for changing ODB.
    void onCmdSwitchOdb(int index);
    

    //@}

private:

    /// Undefined copy constructor (this class does not have copy semantics).
    ///< Object to be copied.
    gfwContextBar(const gfwContextBar& source);

    /// Undefined assignment operator (this class does not have copy semantics).
    ///< Source object for assignment values.
    gfwContextBar& operator=(const gfwContextBar& source);

    /// Creates the contents of the context bar:
    void createContents();

    // proxy call-backs

    /// Proxy callback when part repository changes.
    static void partProxyCB(
        void* clientPtr, 	///< This pointer set when registering callback with proxy.
        bool dataIsValid	///< Flag indicating if proxy's data is valid.
    );

    /// Proxy callback when step repository changes.
    static void stepProxyCB(
        void* clientPtr, 	///< This pointer set when registering callback with proxy.
        bool dataIsValid	///< Flag indicating if proxy's data is valid.
    );

    /// Proxy callback when step repository changes.
    static void modelProxyCB(
        void* clientPtr, 	///< This pointer set when registering callback with proxy.
        bool dataIsValid	///< Flag indicating if proxy's data is valid.
    );

    /// Proxy callback when odb repository changes.
    static void odbProxyCB(
        void* clientPtr, 	///< This pointer set when registering callback with proxy.
        bool dataIsValid	///< Flag indicating if proxy's data is valid.
    );

    /// Proxy callback when sketch repository changes.
    static void sketchProxyCB(
        void* clientPtr, 	///< This pointer set when registering callback with proxy.
        bool dataIsValid	///< Flag indicating if proxy's data is valid.
    );

    /// Proxy callback when current context changes.
    static void contextChangedCB(
        void* clientPtr, 	///< This pointer set when registering callback with proxy.
        bool dataIsValid	///< Flag indicating if proxy's data is valid.
    );

    /// Proxy callback when assembly display options change.
    static void assemblyDispChangedCB(
        void* clientPtr, 	///< This pointer set when registering callback with proxy.
        bool dataIsValid	///< Flag indicating if proxy's data is valid.
    );

    // Methods to update context.

    /// Updates which combo boxes are visible based on current context.
    void updateContextBar();

    // Method that is set on the main window to be called after the
    // plugin toolset is constructed.
    static void updateModuleNamesCB();

    // Updates the module name lists, which may have changed since the app was
    // initially created if the user had plugins which registered modules.
    void updateModuleNames();

    /// Updates the values in the visible combo boxes based on current context.
    void updateContextValues();

    /// Updates proxy registration based on current context.
    void updateProxies();

    /// Updates the currently displayed object when the module changes.
    void updateObjectToDisplayForModuleChange();

    /// Updates the currently displayed object when the model changes.
    void updateObjectToDisplayForModelChange(
        const QString& modelName	///< New model name.
    );


    // Methods to send a command to cahnge context.

    /// Sends a command to change the current part.
    void sendCurrentPartCmd(bool sucess = true);

    /// Sends a command to change to the assembly.
    void sendCurrentAssyCmd(bool success = true);

    /// Sends a command to change the current step.
    void sendCurrentStepCmd();

    /// Sends a command to change the current odb.
    void sendCurrentOdbCmd();

    /// Callback to send command to change model when no pending commands.
    void sendCurrentModelCmd(bool sucess = true);

    /// Callback to send command to change assembly display attributes when no pending commands.
    void sendSetAttributes(bool sucess = true);

    /// Callback triggered for changing display options when there are no pending commands.
    noCmdsCB* okToSend; // 256, 32

    // Methods to update the values in the various combos.

    /// Set the current part and display it in the part combo box.
    void setCurrentPart();

    /// Set the current odb and display it in the odb combo box.
    void setCurrentOdb();

    /// Set the part/assembly toggle to assembly
    void setAssembly();

    static gfwContextBar* theContextBar;

    // Proxies to query for various containers

    /// Part container proxy.
    gfwPartReposProxy* partProxy; // 264, 33
    bool inOpenMdb; /// 272, Indicator if opening a new cae file.

    /// Part container proxy.
    gfwSketchReposProxy* sketchProxy; // 280, 35

    /// Step container proxy.
    gfwStepContainerProxy* stepProxy; // 288, 36

    // todo, optimizationTaskProxy // 296, 37
    /// Odb container proxy.
    sesGOdbDictProxy* odbProxy; // 304, 38

    // todo, sesG_MdbDataDictProxy* odbModelDataProxy // 312, 39 

    /// Assembly display optionsproxy.
    sesGAssemblyDisplayProxy* dispProxy; // 320, 40

    // Widgets used for the layout of the context bar

    /// Module combo box.
    QLabel* moduleLabel;
    SAMComboBox* moduleCombo; // 328, 41

    /// Model combo box.
    QLabel* modelLabel;
    SAMComboBox* modelCombo; // 336, 42

    /// Sketch combo box.
    SAMComboBox* sketchCombo; // 344, 43

    /// Part combo box.
    QLabel* partLabel;
    SAMComboBox* partCombo; // 352, 44

    /// Part/Assembly toggle buttons and part combo.
    QHBoxLayout* partAssyFrame; // 360, 45
    QRadioButton* partAssyToggleBtn[2]; // 368, 46; 376, 47
    SAMComboBox* partAssyPartCombo; // 384, 48

    /// Step combo box.
    QLabel* stepLabel;
    SAMComboBox* stepCombo; // 392, 49

    // Task combo box
    SAMComboBox* taskCombo; // 400, 50

    /// ODB ombo box.
    QLabel* odbLabel;
    SAMComboBox* odbCombo; // 408, 51

    // Variables to store the current context information.

    /// Current module name.
    QString currentModuleName; // 416, 52; 424, 53

    /// Current model name.
    QString currentModelName;// 432, 54; 440, 55

    /// Current part name.
    QString currentPartName;// 448, 56; 456, 57
	QString currentStepName;

    /// Current assembly display option step name.
    QString setAttrStepName; // 464, 58; 472, 59

    /// Current viewport context.
    sesGVpContext currentContext; // 496

    // Special variables to distinguish user changing context vs. commands changing context.

    /// Part name entered by user into part combo.
    QString userPartName; // 1200, 150; 1208, 151

    /// Model name entered by user into model combo.
    QString userModelName;// 1216, 152; 1224, 153

    /// Flag set to true if path for current object to display changed otherwise set to false.
    bool pathChanged; // 1232, 1232


    /// Module names obtained from the guiRole.
    cowListString moduleNames; // 1240

    /// Translated module names obtained from the mainWindow.
    cowListString i18nModuleNames; // 1272

    /// Command done callback for setting current module.
    gfwContextSwitchModule* setModuleCmd; // 1304, 163

    /// Command done callback for setting current model.
    gfwContextBarModelCmdCB* setModelCmdCB; // 1312, 164

    
    /// Callback triggered when cancelling all modes for module change.
    gfwCancelModesCB* cancelAllModesForModuleCB; // 1320, 165

    /// Callback triggered when cancelling all modes for part change.
    gfwCancelModesCB* cancelAllModesForPartCB; // 1328, 166

    /// Callback triggered when cancelling all modes for switch to assembly.
    gfwCancelModesCB* cancelAllModesForAssyCB; // 1336, 167

    /// Callback triggered when cancelling all modes for model change.
    gfwCancelModesCB* cancelAllModesForModelCB; // 1344, 168

    /// Callback triggered when cancelling all modes for step change.
    gfwCancelModesCB* cancelAllModesForStepCB; // 1352, 169

    /// Callback triggered when cancelling all modes for odb change.
    gfwCancelModesCB* cancelAllModesForOdbCB; // 1368, 171

    /// Callback triggered to change model when there are no pending commands.
    gfwCancelModesCB nopendingCommandsForModel; // 1376

    /// Callback triggered to change part when there are no pending commands.
    gfwCancelModesCB nopendingCommandsForPart; // 1416

    /// Callback triggered to change to assy when there are no pending cmds.
    gfwCancelModesCB nopendingCommandsForAssy; // 1456

    /// Method called to issue command list when there are no pending commands.
    gfwCancelModesCB nopendingCommandsForList; // 1496
    
    /// Callback method called to change part after modes are canceled.
    void cancelModesSetPart(bool);

    /// Callback method called to change to assembly after modes are cancelled.
    void cancelModesSetAssy(bool);

    /// Callback method called to change model after modes are canceled.
    void cancelModesSetModel(bool);

    /// Callback method called to change step after modes are canceled.
    void cancelModesSetStep(bool);

    /// Callback method called to change odb after modes are canceled.
    void cancelModesSetOdb(bool);

    /// Callback method called to send command list when no pending commands.
    void okToSendList(bool);

    // Command list processing.

    /// List of commands to be sent when no there are pending commands.
    cowListString commandList; // 1536

    /// Sends the command list to be processed.
    void sendCommandList(cmdGCommandDoneCB* cb = 0);

    /// Callback after proccesing of the command list completes.
    cmdGCommandDoneCB* pendingListCB; // 1568, 196

    QHBoxLayout* mainLayout;
};


// Internal callback class to handle command done processing.
// Only required method is the cmdContinue to handle the command reply.

class gfwContextBarModelCmdCB : public cmdGCommandDoneCB
{
public:

    gfwContextBarModelCmdCB(gfwContextBar& bar) : contextBar(bar) {}
    ~gfwContextBarModelCmdCB();

    void cmdContinue();

private:

    gfwContextBar& contextBar;
};

#endif   // #ifdef gfwContextBar_h