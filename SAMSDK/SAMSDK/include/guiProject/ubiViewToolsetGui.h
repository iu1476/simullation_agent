#ifndef ubiViewToolsetGui_h
#define ubiViewToolsetGui_h

// Begin Local Includes
#include <SQTGAPI.h>
#include <SAMToolsetGui.h>
#include <cmdGCommandDoneCB.h>
#include <mmgGRemoteModeInstaller.h>
#include <omnSimpleCallback.h>
#include <omiSingleton.h>

#include <SAMComboBox.h>

class ubiGraphicsOptionsForm;
class ubiViewCutManagerForm;
class ubiViewDisplayManagerForm;

class SAMMenu;
class SAMToolBar;
class ubiViewToolsetGui;

typedef omnSimpleCallback<ubiViewToolsetGui> ubiViewToolCB;

//
// Class definition
//
class ubiViewToolsetGuiData;

class SQTGAPI ubiViewToolsetGui : public SAMToolsetGui, public omiSingleton<ubiViewToolsetGui>
{
    Q_OBJECT

public:

    ubiViewToolsetGui();
    // Destructor
    ~ubiViewToolsetGui();

public:
    /// Creates the toolset's menu items.
    ///< Parent Widget.
    void createMenuItems();

    /// Creates the toolset's toolbar items.
    ///< Parent Widget.
    void createToolbarItems();

    /// Activates the toolset. If no mode factory, then this can be empty.
    virtual void activate();

    /// Deactivates the toolset. If no mode factory, then this can be empty.
    virtual void deactivate();

    /// Shows the GUI components in the menubar, toolbar, and toolbox.
    virtual void show(
        uint location	    ///< Location where GUI components are placed.
    );

public Q_SLOTS:
    void onCmdOpenGraphicsOptions();
    void onCmdResetView();

private:
    //Forms:
    ubiGraphicsOptionsForm* graphicsOptionsForm;
    ubiViewCutManagerForm* viewCutManagerForm;
    ubiViewDisplayManagerForm* viewDisplayManagerForm;

    // Methods for GUI termination:
    void ConfirmOpenGraphicsOptions(bool);
    void ConfirmOpenViewCutManager(bool);
    void ConfirmOpenViewDisplayManager(bool);

private:
	static void contextCB(void* clientPtr, bool dataIsValid);

    // Members:
    ubiViewToolCB* graphicsOptionsCB;	// open graphic options dialog callback method used by
                // mmgGModeStack::CancelAllModes
    ubiViewToolCB* viewCutManagerCB;	// open view cut manager dialog callback method used by
                // mmgGModeStack::CancelAllModes
    ubiViewToolCB* viewDisplayManagerCB;	// open view display manager dialog callback method used by
            // mmgGModeStack::CancelAllModes

    SAMMenu* viewPane;

private:

};

#endif  // #ifdef ubiViewToolsetGui_h