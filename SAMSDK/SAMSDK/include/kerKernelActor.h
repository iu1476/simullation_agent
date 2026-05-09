#ifndef kerKernelActor_h
#define kerKernelActor_h

//      Kernel Actor. This is a temporary actor that is meant to 
//      represent the Kernel process in the architecture. This Actor will
//      contain the roles for the interactor, the interpreter, the
//      renderer, and the canvas manager. When the implimentation catches
//      up with the architecture these will be seperate actors in the
//      Kernel process.

// Begin local includes
#include <ipcActor.h>
#include <omiSingletonExplicit.h>

class medMediaRole;
class mmgKModeManagerRole;
class sesKSessionRole;
class smgSceneManagerRole;
class smgSceneManager;
class typArchCompTable;
class omgCatalogManager;
class kerSesPytModule;
class kerPySAMBuiltIn;

class kerKernelActor : public ipcActor, public omiSingletonExplicit<kerKernelActor>
{
    friend int kermain(int, char**);

    kerKernelActor(const ipcSocket& sock, bool ipcEnabled);

public:
    ~kerKernelActor();

    //
    // Main entry point of the actor thread (replacing ipcActor::Main()):
    //
    virtual bool inGui();

    void Main(const char* scriptName, const char* scriptArguments);

    static kerPySAMBuiltIn* GetAbaBuiltInModule();

protected:

private:
    static const ipcIdent actorId;

    // All Roles should be implemented as instances of omi_Singleton
    // or omi_SingletonExplicit. Do not add any more pointers to
    // Roles. If you change one of the following Roles to one of the
    // singleton forms, remove the pointer below.

    // Mode Support role
    mmgKModeManagerRole* modeMgrRole; // 312, 39

    medMediaRole* m_pmedMediaRole; // 320, 40
    smgSceneManager* m_psmgDefaultSM; // 328, 41
    smgSceneManagerRole* m_psmgSceneManagerRole; // 336, 42

    // Catalog Manager
    omgCatalogManager* catalogManager; // 344, 43

    // Session Module
    kerSesPytModule* sessionModule; // 352, 44

    void ProcessStartupCmds(
        int recover_file_cmd,
        char* recover_filename,
        char* startup_filename
    );

    bool m_bAttachToGui; // 360
};

#endif  // #ifdef kerKernelActor_h
