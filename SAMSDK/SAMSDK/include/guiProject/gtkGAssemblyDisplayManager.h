#ifndef gtkGAssemblyDisplayManager_h
#define gtkGAssemblyDisplayManager_h

// Begin Local Includes

#include <cowMap.h>
#include <gtkCDisplayEnums.h>
#include <gtkGAssemblyDisplayState.h>
#include <omiSingleton.h>
#include <sesGAssemblyDisplayProxy.h>
#include <sesGCurrentViewProxy.h>


class QString;
class omuArguments;

COWMAP_ITER_DECL(int, gtkGAssemblyDisplayState, AssemblyDispStateMap);

class gtkGAssemblyDisplayManager : public omiSingleton<gtkGAssemblyDisplayManager>
{
    friend class omiSingleton<gtkGAssemblyDisplayManager>;

public:

    // Destructor:
    ~gtkGAssemblyDisplayManager();

private:

    // Constructor:
    gtkGAssemblyDisplayManager();

    // Copy constructor and operators with no definitions:
    gtkGAssemblyDisplayManager(const gtkGAssemblyDisplayManager&);
    gtkGAssemblyDisplayManager& operator=(const gtkGAssemblyDisplayManager&);

public:

    // Interface for accessing/querying/setting GUI state of a viewport:
    // int -- viewport ID
    inline const gtkGAssemblyDisplayState& ConstGet(int) const;
    inline gtkGAssemblyDisplayState& Get(int);
    inline bool IsMember(int) const;
    
    bool InsertMember(int vp);

    // Interface for sending a command (when needed) to change display of
    // assembly-related objects in the current viewport after switching the
    // module GUI:

    void AdjustDisplay(const QString&);

    // Interface for getting/setting the current step (the step associated with
    // the current viewport):
    // QString -- step name

    QString GetCurrentStep();
    void SetCurrentStep(const QString&);

    // Interface returning the command to set the given step to the current
    // step:

    QString SetCurrentStepCommand(const QString&,
        bool allowSameStep = false);

private:

    // Static method used as a query callback for the current viewport:

    static void CurrentViewportCB(void*, bool);

    // Static method called by AdjustDisplay() to fill in proper command
    // arguments based on the given state:

    static void GetAdjustDisplayCommandArg(
        omuArguments&,		    // command argument
        const QString&,		    // argument keyword name
        gtkCDisplayStateEnum,   // GUI display state
        bool,				    // kernel display state
        const QString&,		    // new module name
        const QString&		    // primary module name
    );

    // Members:
    AssemblyDispStateMap guiStateMap;  // 0 display state for all viewports
    sesGCurrentViewProxy curVpProxy;   // 24 query proxy for current viewport
    int storedVpID; // 464, 116
};


//
// Inline methods
//

inline const gtkGAssemblyDisplayState& gtkGAssemblyDisplayManager::ConstGet(int vpID) const
{
    return (guiStateMap.ConstGet(vpID));
}

inline gtkGAssemblyDisplayState& gtkGAssemblyDisplayManager::Get(int vpID)
{
    return (guiStateMap.Get(vpID));
}

inline bool gtkGAssemblyDisplayManager::IsMember(int vpID) const
{
    return (guiStateMap.IsMember(vpID));
}

#endif  // #ifdef gtkGAssemblyDisplayManager_h