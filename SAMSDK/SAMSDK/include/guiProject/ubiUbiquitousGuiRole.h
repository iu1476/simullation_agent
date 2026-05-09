/* -*- mode: c++ -*- */
#ifndef ubiUbiquitousGuiRole_h
#define ubiUbiquitousGuiRole_h


// Begin local includes

#include <SAMGuiObjectManager.h>

//
// Forward declarations
//

class gfwContextBar;
class ubiUbiquitousGuiRole;
class modGErrorForm;
class modGInfoForm;
class modGWarningForm;
class modGOKWarningForm;
class modGTipForm;
class modGAssemblyWarningForm;
class modGDeleteMeshWarningForm;
class modGDontShowAgainWarningForm;
class modGModelessWarningForm;
class gfwExplorerFragment;

//
// Class definition
//

class ubiUbiquitousGuiRole : public SAMGuiObjectManager
{
    Q_OBJECT
public:

    // Public Interface to find the singleton instance of this Role
    static ubiUbiquitousGuiRole* Instance();

    // destructor:

    ~ubiUbiquitousGuiRole();

    static void Finalize();

    void AddCliCallback();
    void PostStartupDialog();

    void setCliWipReporter();
    void resetWipReporter();

    gfwExplorerFragment* getMdbBranch() const { return mdbBranch; }
    gfwExplorerFragment* getSessionBranch() const { return sessionBranch; }

private:

    static ubiUbiquitousGuiRole* theInstance;  // singleton
    ubiUbiquitousGuiRole();                 // Constructor

    ubiUbiquitousGuiRole(const ubiUbiquitousGuiRole&);
    ubiUbiquitousGuiRole& operator=(const ubiUbiquitousGuiRole&);

    /// Pointer to context bar constructed by this class in the main window.
    gfwContextBar* contextBarAFX; // 256, 32

    modGErrorForm* errorForm; // 264, 33
    modGInfoForm* infoForm; // 272, 34
    modGWarningForm* warningForm; // 280, 35 
    modGOKWarningForm* okWarningForm; // 288, 36
    modGTipForm* tipForm; // 296, 37
    modGAssemblyWarningForm* assyWarningForm; // 304, 38
    modGDeleteMeshWarningForm* deleteMeshWarningForm;  // 312, 39
    modGDontShowAgainWarningForm* dontShowAgainWarningForm; // 320, 40
    modGModelessWarningForm* modelessWarningForm; // 328, 41

    gfwExplorerFragment* rootBranch; // 336, 42
    gfwExplorerFragment* mdbBranch; // 344, 43
    gfwExplorerFragment* sessionBranch; // 352, 44
    gfwExplorerFragment* viewportsBranch; // 360, 45
};

#endif  // #ifdef ubiUbiquitousGuiRole_h