#ifndef engGInertiaToolsetGui_h
#define engGInertiaToolsetGui_h

// Begin Local Includes

#include <SAMToolsetGui.h>
#include <omiSingleton.h>
#include <mmgGRemoteModeInstaller.h>

// Forward declaration

class SAMMenu;
class SAMModuleGui;
class gutNonPropagatingFragment;
class engGInertiaRepository;
class engGCrackRepository;

class engGInertiaToolsetGui : public SAMToolsetGui, public omiSingleton<engGInertiaToolsetGui>
{
    // Friend class:
    friend class omiSingleton<engGInertiaToolsetGui>;
public:
    ~engGInertiaToolsetGui();

    /// Activates the toolset.
    virtual void activate();

    /// Deactivates the toolset.
    virtual void deactivate();

    /// Creates the toolset's menu items.
    ///< Parent module.
    SAMMenu* createMenuItems(SAMModuleGui* module, SAMMenu* parent);

    void createAssemblyBranches(const QString& moduleName, bool primary);
    void createPartBranches(const QString& moduleName, bool primary);

    // Interface to return the funcs for the mode factory

private:


    engGInertiaRepository* inertiaRepository;

    engGInertiaToolsetGui();

    // Data Members:
    gutNonPropagatingFragment* partInertiaBranch;
    gutNonPropagatingFragment* assyInertiaBranch;
};

#endif  // #ifdef engGInertiaToolsetGui_h
