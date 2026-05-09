/* -*- mode: c++ -*- */
#ifndef SAMModuleGui_h
#define SAMModuleGui_h


// Includes

// Begin local includes
#include <SQTIAPI.h>
#include <SAMGuiObjectManager.h>
#include <SAMToolsetGui.h>
#include <SAMProcedureToolsetGui.h>
#include <cowListUint.h>
#include <mduCModule.h>
#include <QString>

// Forward declarations

class SAMModuleToolbox;
/*todo
class FXComposite;
class FXIcon;
class FXMenuTitle;
class FXMenubar;
class FXPopup;
class FXToolbar;
*/
class guiActor;
class mduGModuleManagerRole;


//  This class also provides a mechanism for creating and initializing the GUI
//  components when switching into a module for the first time.
//  It also provides a mechanism to show/hide the components on subsuquent
//  switches.
//  It also provides a mechanism  for registering toolsets supported by the
//  module and for incorporating the GUI items from the toolset into the
//  menubar, toolbar, and toolbox.

/**
 *  This is the base class for module GUIs and provides an interface for module
 *  GUI management.
 */
class SQTIAPI SAMModuleGui :public SAMGuiObjectManager, public mduCModule
{
    friend class mduGModuleManagerRole;
    friend class guiActor;

    Q_OBJECT
public:

    /// Virtual destructor.
    virtual ~SAMModuleGui();

    /// Returns the name of the module given on construction.
    QString getModuleName() const { return moduleName; }

    /// Returns the current module GUI.
    static SAMModuleGui* getCurrentModuleGui();

    /// Deactivates and hides the module's GUI components in the menubar, toolbar and toolbox.
    virtual void hide(
        uint location	    ///< Location where gui components are placed.
    );

    /// Activates and shows the module's GUI components in the menubar, toolbar and toolbox.
    virtual void show(
        uint location	    ///< Location where gui components are placed.
    );

    /// Called when a switch to this module has been completed.
    /// By default does not do anything.
    virtual void doCustomTasks();

    /// Returns the list of registered toolsets
    QObjectList getToolsets() const { return toolsets; }

    /// Returns a procedure form given the form's class name.
    virtual SAMProcedureForm* getProcedureForm(
        const QString& formNm	    ///< Class name  of the form.
    );

    /// Returns a form given the form's class name.
    virtual SAMForm* getForm(
        const QString& formNm	    ///< Class name  of the form.
    );

    /// Returns a  procedure given the procedures's class name.
    virtual SAMGuiMode* getProcedure(
        const QString& procNm	    ///< Class name  of the procedure.
    );

    /// Returns the command string to initialize the toolsets in the kernel
    /// that are corresponding to the toolsets registered with the module GUI.
    QString getToolsetKernelInitializationCommands() const;


    /// Returns the target of the given shortcut function
    QObject* getTargetFromFunction(const QString& func);
    /// Returns the selector of the given shortcut function
    int getSelectorFromFunction(const QString& func);

    // Returns the module's toolset GUI pointer.
    SAMToolsetGui* i_getToolset(
        const QString& name	    ///< Name of toolset to be retrieved.
    ) const;

    // Returns the module's procedure toolset GUI pointer.
    SAMProcedureToolsetGui* i_getProcedureToolset(
        const QString& name	    ///< Name of procedure toolset to be retrieved.
    ) const;

    // Hides the module's GUI components in the menubar, toolbar and toolbox.
    void i_hideAndDeactivate(
        uint location	    ///< Location where gui components are placed.
    );

    // Shows the module's GUI components in the menubar, toolbar and toolbox.
    void i_showAndActivate(
        uint location	    ///< Location where gui components are placed.
    );

    // Checks to see if the new module's toolsets are supported.
    void i_checkToolsets(
        SAMModuleGui* newModule	/// Point to the new switched into module.
    );

    void i_setNextModule(SAMModuleGui* nxtMod) { nextModule = nxtMod; }

    /// Flags for the object to display.
    enum DisplayTypes
    {
        PART = 0x00000001,  ///< Displays a part primary object.
        ASSEMBLY = 0x00000002,  ///< Displays an assembly primary object.
        ODB = 0x00000004,  ///< Displays an ODB primary object.
        XY_PLOT = 0x00000008,  ///< Displays an XY plot primary object.
        SKETCH = 0x00000010   ///< Displays a sketch primary object.
    };

    /// Returns the type of the primary objects which may be displayed when
    /// this module is active (this currently assumes a single type).
    virtual uint getTypesToDisplay() const;

public:

    /// Registers a toolset (called during construction of derived modules).
    void registerToolset(
        SAMToolsetGui* tool,	///< Pointer to toolset being registered.
        uint opts		///< Options for creating toolset GUI components.
    );

    /// Registers a procedure toolset (called during construction of derived modules).
    void registerProcedureToolset(
        SAMProcedureToolsetGui* tool    ///< Pointer to procedure toolset being registered.
    )
    {
        procedureToolsets.append(tool);
    }

    /// Unregisters a toolset.
    void unregisterToolset(
        const QString& name    ///< Name of toolset to unregister.
    );

    // Returns the option value from the toolset options list.
    uint getToolsetOptions(int) const;

protected:

    /// Constructor.
    SAMModuleGui(
        const QString& moduleName, 	///< Module name passed in from derived modules.
        uint displayTypes		///< Types of primary objects that this module may display.
    );

    // The ObjectToDisplay is part of the protocol for switch
    // module. When a module GUI is activated the TypeToDisplay is
    // requested by the Module Manager Role and that type is set in the
    // kernel

    // Members:

    /// List of the module's toolset pointers.
    QObjectList  toolsets; // 272

    /// List of the module's procedure toolset pointers.
    QObjectList  procedureToolsets; // 296

    /// Module's name passed in on construction from derived modules.
    QString moduleName; // 320, 40; 328, 41

    /// Activates the module during switch processing (allows for module specific activation requirements).
    virtual void activate();

    /// Deactivates the module when switching out (allows for module specific deactivation requirements).
    virtual void deactivate();

    /// Sets the current module GUI.
    static void setCurrentModuleGui(
        SAMModuleGui* moduleGui    ///< Current Module GUI pointer
    );

private:

    /// Undefined copy constructor (this class does not have copy semantics).
    SAMModuleGui(
        const SAMModuleGui& source	///< Object to be copied.
    );

    /// Undefined assignment operator (this class does not have copy semantics).
    SAMModuleGui& operator=(
        const SAMModuleGui& source   	///< Source object for assignment values.
        );

    /// Current module GUI pointer which is set when switching modules.
    static SAMModuleGui* currentModuleGui;


    cowListUint toolsetOptions;   ///< 336, List of flags indicating location of toolset.

    uint typesToDisplay;  ///< 368, 92 Types of primary objects that this module may display.
    SAMModuleGui* nextModule; // 376, 47 next module to be activated

    // activate shortcuts and then activate module
    void engage();

    // deactivate shortcuts and then deactivate module
    void disengage();
};


#endif // #ifdef SAMModuleGui_h