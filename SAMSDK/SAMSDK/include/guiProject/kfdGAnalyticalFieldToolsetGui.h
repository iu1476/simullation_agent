/* -*- mode: c++ -*- */
#ifndef kfdGAnalyticalFieldToolsetGui_h
#define kfdGAnalyticalFieldToolsetGui_h

//
// Begin Local Includes
//
#include <mmgGModeInstaller.h>
/*todo
#include <mmgGRemoteModeInstaller.h>
*/
#include <kfdGAnalyticalFieldContProxy.h>

#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <kfdGAnalyticalFieldRepository.h>
#include <omuPrimType.h>

//
// Forward declarations
//

class gfwExplorerFragment;
class kfdGAnalyticalFieldManagerDB;

class mmgGModeInstaller;
class modGManagedForm;
class mmgGFormInstaller;
class mmgGRemoteModeInstaller;

class kfdGAnalyticalFieldListForm;
class kfdGObjectListForm;

class SAMMenu;

//
// Class definition
//

class kfdGAnalyticalFieldToolsetGui : public SAMToolsetGui, public omiSingleton<kfdGAnalyticalFieldToolsetGui>
{

    // Friend class:
    friend class omiSingleton<kfdGAnalyticalFieldToolsetGui>;

public:
    // Destructor
    ~kfdGAnalyticalFieldToolsetGui();

    /// Activates the toolset.
    virtual void activate();

    /// Deactivates the toolset.
    virtual void deactivate();

    virtual void doCustomTasks();

    /// Creates the toolset's menu items.
    void createMenuItems(
        SAMMenu* parent	    ///< Parent Widget.
    );

    kfdGAnalyticalFieldRepository* AnalyticalFieldRepository() const
    {
        return analyticalFieldRepository;
    }

    kfdGAnalyticalFieldContainerProxy* AnalyticalFieldProxy() const { return analyticalFieldProxy; }

    // proxy accessors
    cowListString AnalyticalFieldKeys() { return analyticalFieldProxy->Keys(); }
    cow2DArrayString AnalyticalFieldSummary() { return analyticalFieldProxy->Summary(); }

    void createAnalyticalFieldFragment(
        const QString& moduleName,
        bool primary = false);

protected:

    kfdGAnalyticalFieldToolsetGui();              // Constructor

private:

    QString BuildAnalyticalFieldsCmd(const QString& string, omuObjectToDisplayTypeEnm displayType) const;
    void onAssemblyCheckTerminated();
    static void AssemblyCheckModeTerminateCB(void* self, void* installer);
    static void contextCB(void* clientPtr, bool dataIsValid);
    void UpdateGuiOnModelChange(const QString newModelName);
    QString currentModelName;

    SAMMenu* analyticalFieldPane; // 280, 35

    // Forms
    kfdGAnalyticalFieldListForm* kfdListForm; // 320, 40
    kfdGObjectListForm* kfdObjectListForm; // 328, 41

    // Member for mode installers:

    mmgGRemoteModeInstaller* miAssemblyCheck;

    //////////////////////////////////////////////////////////
    // Analytical Fields Management.
    kfdGAnalyticalFieldContainerProxy* analyticalFieldProxy; // 344, 43

    kfdGAnalyticalFieldRepository* analyticalFieldRepository; // 368, 46

    gfwExplorerFragment* analyticalFieldsFragment; // 376, 47
};

#endif  // #ifdef kfdGAnalyticalFieldToolsetGui_h