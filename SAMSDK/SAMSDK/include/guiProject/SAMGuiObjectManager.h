/* -*- mode: c++ -*- */
#ifndef SAMGuiObjectManager_h
#define SAMGuiObjectManager_h


// Includes

// Begin local includes
#include <SQTIAPI.h>

#include <QObject>
#include <QString>

#include <cowMapString2String.h>
#include <cowListString.h>

// Forward declarations
class SAMDialog;
class SAMForm;
class SAMMenuCommand;
class SAMMenu;
class SAMToolBar;
class SAMGuiMode;
class SAMProcedureForm;
class SAMToolbarGroup;
class SAMToolboxGroup;
//class QWidget;
class QMenu;
class QToolBar;
class QAction;

typedef QWidget* SAMWindowPtr;
COWLIST_ITER_DECL(SAMWindowPtr, cowListSAMWindowPtr);

/// Flags for GUI locations.
enum SAMGuiLocation
{
    GUI_IN_NONE = 0,		///< GUI has no components in standard locations.
    GUI_IN_MENUBAR = 0x01000000, 	///< GUI has components in the menubar
    GUI_IN_TOOL_PANE = 0x02000000, 	///< GUI has components in the Tools pull down pane.
    GUI_IN_TOOLBAR = 0x04000000,  	///< GUI has components in the toolbar.
    GUI_IN_TOOLBOX = 0x08000000  	///< GUI has components in the toolbox.
};

/**
 *  This is a base class for management of GUI components found in the menubar,
 *  toolbar, and toolbox.
 */
class SQTIAPI SAMGuiObjectManager :public QObject
{
    Q_OBJECT
private:
    friend class SAMMenuCommand;
    friend class SAMMenu;
    friend class SAMToolBar;

public:
    /// Virtual destructor.
    virtual ~SAMGuiObjectManager();

    /// Hides the GUI components in the menubar, toolbar, and toolbox.
    virtual void hide(
        uint location	    ///< Location where GUI components are placed.
    );

    /// Shows the GUI components in the menubar, toolbar, and toolbox.
    virtual void show(
        uint location	    ///< Location where GUI components are placed.
    );

    /// Returns the command that should initialize the corresponding module or
    /// toolset in the kernel. Called by the module manager the first time the
    /// GUI module is switched into.
    virtual QString getKernelInitializationCommand() const;

    /// Returns a procedure form given the form's class name.
    virtual SAMProcedureForm* getProcedureForm(
        const QString& formNm	    ///< Class name  of the form.
    );

    /// Returns a form given the form's class name.
    virtual SAMForm* getForm(
        const QString& formNm	    ///< Class name  of the form.
    );

    /// Returns a procedure given the procedures's class name.
    virtual SAMGuiMode* getProcedure(
        const QString& procNm	    ///< Class name  of the procedure.
    );

    /// Returns the list of shortcut functions managed by this gui object manager.
    QObjectList getShortcutFunctions() const { return shortcutFunctions; }

    /// Returns the target of the given shortcut function
    QObject* getTargetFromFunction(const QString& func);
    /// Returns the selector of the given shortcut function
    int getSelectorFromFunction(const QString& func);

public slots:
    // Message handler for performing clean-up tasks after a dialog box is
    // popped down.
    void onDialogPoppedDown();
    
    // Message handler for deleting dialogs that are popped down and should be
    // destroyed.
    void onUpdate();

public:
    // Adds a form into the list.
    void i_addForm(
        SAMForm* form	    // Form to be added into list.
    );
    // Adds a procedure form into the list.
    void i_addProcedureForm(
        SAMForm* form	    // Form to be added into list.
    );
    // Adds a procedure into the list.
    void i_addProcedure(
        SAMGuiMode* proc    // Procedure to be added into list.
    );

    //  loop through all toolbar and toolbox groups and AFXToolButtons and
    //  AFXFlyoutItems check to see if tgt/sel matches shortcut and if so...
    //  add icon
    virtual void i_addIconsToShortcuts();

    // Returns a list of modified dialogs in all GUI object managers.
    static cowListString i_getModifiedDialogs();

    // Cancels all forms in all GUI object managers.
    static void i_cancelAllForms();

    // Add name of python module being imported to the list and return true if first time.
    // This is checked in getKernelInitialization to avoid repetition of python import statements.
    static bool i_addImportModule(
        const char* modNm	    ///< Name used as python identifier for a module
    );

    static void i_finalizePtrs();

    static void moduleChanged();

    // Returns the list of toolbar groups that can be shown or hidden.
    QObjectList  i_getToolbarGroups() const { return toolbarGroups; }

    /// Returns the toolbar group specified by the given name argument.
    SAMToolbarGroup* getToolbarGroup(
        const QString& name  ///< A String that specifies the toolbar to get.
    ) const;

    // Returns the list of toolbox groups that can be shown or hidden.
    QObjectList  i_getToolboxGroups() const { return toolboxGroups; }

    // Returns the list of icons used in toolbars and toolboxes.
    QObjectList  i_getIcons() const { return icons; }

protected:

    /// Constructor.
    SAMGuiObjectManager();

    /// Returns the dialog box with the specified widget key.
    SAMDialog* getDialog(
        const QString& widgetAlias    ///< Dialog box alias.
    );

    /// Registers the given dialog box and its widget key with the manager and
    /// posts the dialog box.
    void registerAndShowDialog(
        SAMDialog* dialog   ///< Dialog box.
    );

    /// Registers the given dialog box and its widget key with the manager and
    /// posts the dialog box as a modal dialog box.
    void registerAndShowModalDialog(
        SAMDialog* dialog   ///< Dialog box.
    );


    /// Unregisters the dialog box of the given widget key from the manager.
    bool unregisterDialog(const QString& widgetAlias ///< Dialog box alias.
    );

    /// Records the persistent attributes of the dialog box of the given widget key.
    void recordDialogAttributes(const QString& widgetAlias ///< Dialog box alias.
    );

    /// Returns a list of modified dialogs in this GUI object manager.
    cowListString getModifiedDialogs();

    /// Cancels this gui object manager's forms if okToCancel.
    void cancelAllForms();


    /// Sends the given command string (which can contain multiple commands,
    /// separated by command delimiters).
    virtual void sendCommandString(
        const QString& command,        ///< Command string.
        bool writeToReplay = true,    ///< true if commands should be written to the replay file; false if not.
        bool writeToJournal = false   ///< true if commands should be written to the journal file; false if not.
    );

    //bool findShortcutIcon(SAMGuiObjectManager* go, AFXShortcutFunction* sf);

    // Members:

     /// List of icons used in toolbars and toolboxes
    QObjectList icons; // 8

    /// List of all GUI object manager instances (read only).
    static QObjectList instances() { return instanceList(); }

    /// List of menu titles/cascades/commands that can be shown or hidden.
    QObjectList menuObjects; // 32

    /// List of functions that support shortcut.
    QObjectList shortcutFunctions; // 56

    /// List of toolbar groups that can be shown or hidden.
    QObjectList toolbarGroups; // 80

    /// List of toolbox groups that can be shown or hidden.
    QObjectList toolboxGroups; // 104

    QObjectList forms;		///<  128, List of forms owned by the module or toolset.

    QObjectList procedureForms;///< 152, List of procedure forms owned by the module or toolset.

    QObjectList procedures;	///<  176, List of procedures owned by the module or toolset.

    /// Adds a menu title to a list to allow for key and visibility management.
    virtual void addMenuObject(
        QMenu* menuObject	    ///< Menu command/cascade/title to be added into list.
    );

    void i_addMenuCommand(
        SAMMenuCommand* menuCmd	    ///< Menu command that support accelerators.
    );

    /// Adds a toolbar group to a list to allow for key and visibility management.
    virtual void addToolbarGroup(
        QToolBar* group	    ///< Toolbar group to be added into list.
    );

    /// Adds a toolbox group to a list to allow for key and visibility management.
    virtual void addToolboxGroup(
        QWidget* group	    ///< Toolbar group to be added into list.
    );

    /// Removes a toolbar group from the list.
    void removeToolbarGroup(
        QWidget* group	    ///< Toolbar group to be added into list.
    );

    /// Removes a toolbox group from the list.
    void removeToolboxGroup(
        QWidget* group	    ///< Toolbar group to be added into list.
    );

    /// Deletes all registered dialogs that are awaiting destruction.
    void destroyDialogs();

    QObjectList dialogsToDelete;   ///< 224, Dialogs that are popped down and should be deleted.
    
    static cowListString* importedModules;

    virtual void onModuleChanged();

private:

    /// Undefined copy constructor (this class does not have copy semantics).
    SAMGuiObjectManager(
        const SAMGuiObjectManager& source	///< Object to be copied.
    );

    /// Undefined assignment operator (this class does not have copy semantics).
    SAMGuiObjectManager& operator=(
        const SAMGuiObjectManager& source   	///< Source object for assignment values.
        );

    static QObjectList& instanceList();
};

#endif // #ifdef SAMGuiObjectManager_h