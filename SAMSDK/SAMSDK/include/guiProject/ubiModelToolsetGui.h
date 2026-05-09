#ifndef ubiModelToolsetGui_h
#define ubiModelToolsetGui_h

// Begin Local Includes
#include <ubiUBIAPI.h>
#include <mmgGModeInstaller.h>
#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <ubiModelRepository.h>


class SAMMenu; // todo
class ubiModelManagerDB;

class modGManagedForm;
class mmgGFormInstaller;
class gfwExplorerFragment;


//
// Class definition
//

class ubiModelToolsetGuiData;

class UBIAPI ubiModelToolsetGui : public SAMToolsetGui, public omiSingleton<ubiModelToolsetGui>
{
    Q_OBJECT

public:

    ubiModelToolsetGui();
    // Destructor
    ~ubiModelToolsetGui();

public slots:
    void onCmdCopyObjects();

public:
    /// Creates the toolset's menu items.
    ///< Parent Widget.
    void createMenuItems();

    // Creates the rootAssembly explorer fragment, optionally setting the
    // current module as primary.
    void createRootAssemblyFragment(const QString& moduleName, bool primary = false);

    /// Activates the toolset. If no mode factory, then this can be empty.
    virtual void activate();

    /// Deactivates the toolset. If no mode factory, then this can be empty.
    virtual void deactivate();

    ubiModelRepository* Repository() const
    {
        return	modelRepository;
    }
    void SetUpModelProxy();


private:
    ubiModelRepository* modelRepository; // 280, 35

    SAMMenu* modelPane; // 288, 36

    gfwExplorerFragment* modelsBranch; // 296, 37
    gfwExplorerFragment* rootAssemblyBranch; // 304, 38
};

#endif  // #ifdef ubiModelToolsetGui_h