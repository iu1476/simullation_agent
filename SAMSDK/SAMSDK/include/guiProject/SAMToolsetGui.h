/* -*- mode: c++ -*- */
#ifndef SAMToolsetGui_h
#define SAMToolsetGui_h

// Begin Local Includes
#include <SQTIAPI.h>
#include <SAMGuiObjectManager.h>

// Forward declarations
/*
class FXComposite;
class FXToolbar;
*/
class SAMToolButton;
class SAMModuleToolbox;
class SAMMenuCommand;

// Class definition

//  Modules register on toolsets giving a location option for the toolset components.
//  Based on the location, the appropriate create item methods are called with the
//  module's GUI component as a parent.

/**
 *  This is the base class for toolset GUIs and provides an interface for  managing
 *  the toolset's GUI items. It provides a mechanism to add in menubar, toolbar, and
 *  toolbox GUI items.
 */
class SQTIAPI SAMToolsetGui : public SAMGuiObjectManager
{
    Q_OBJECT
public:

    /// Destructor.
    virtual ~SAMToolsetGui();

public:

    /// Constructor.
    SAMToolsetGui(
        const QString& toolsetName  ///< Toolset name passed in from derived toolsets.
    );

    /**/
    /// Adds a menu title to a list to allow for key and visibility management.
    virtual void addMenuObject(
        QMenu* menuObject	    ///< Menu command/cascade/title to be added into list.
    );

    /// Adds a toolbar group to a list to allow for key and visibility management.
    virtual void addToolbarGroup(
        QToolBar* group	    ///< Toolbar group to be added into list.
    );

    /// Adds a toolbox group to a list to allow for key and visibility management.
    virtual void addToolboxGroup(
        QWidget* group	    ///< Toolbar group to be added into list.
    );

public:
    /// Hides the GUI components in the menubar, toolbar, and toolbox.
    virtual void hide(
        uint location     ///< Flags indicating the location where GUI components are placed. Possible values are GUI_IN_NONE, GUI_IN_MENUBAR, GUI_IN_TOOL_PANE, GUI_IN_TOOLBAR, and GUI_IN_TOOLBOX.
    );

    /// Shows the GUI components in the menubar, toolbar, and toolbox.
    virtual void show(
        uint location     ///< Flags indicating the location where GUI components are placed. Possible values are GUI_IN_NONE, GUI_IN_MENUBAR, GUI_IN_TOOL_PANE, GUI_IN_TOOLBAR, and GUI_IN_TOOLBOX.
    );

    /// Activates the toolset (if there is no mode factory, then this method need
    /// not be redefined).
    virtual void activate();

    /// Deactivates the toolset (if there is no mode factory, then this method
    /// need not be redefined).
    virtual void deactivate();

    /// Returns the name of the toolset given on construction.
    QString getToolsetName() const { return toolsetName; }


    // Deactivate active forms for toolsets not supported in the current module.
    void i_suspendFormsAndDialogs();

    virtual SAMToolButton* i_getHelpToolButton() { return 0; }

private:

    /// Undefined copy constructor (this class does not have copy semantics).
    SAMToolsetGui(
        const SAMToolsetGui& source	///< Object to be copied.
    );

    /// Undefined assignment operator (this class does not have copy semantics).
    SAMToolsetGui& operator=(
        const SAMToolsetGui& source   	///< Source object for assignment values.
        );

    /// Toolset's name passed in on construction from derived toolsets.
    QString toolsetName; // 256, 32; 264, 33

    // activate shortcuts and then activate toolset
    void engage();

    // deactivate shortcuts and then deactivate toolset
    void disengage();

};

#endif  // #ifdef SAMToolsetGui_h