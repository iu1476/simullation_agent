/* -*- mode: c++ -*- */
#ifndef mduGModuleManagerRole_h
#define mduGModuleManagerRole_h

#include <cmdGCommandDoneCB.h>
#include <mduGModuleLoader.h>
#include <mduGGuiSrvrBase.h>
#include <mduGKerClntBase.h>
#include <Python.h>
#include <cowListString.h>
#include <omuPrimType.h>

class SAMModuleGui;

class mduGModuleManagerRole : public mduGGuiSrvrBase, public cmdGCommandDoneCB
{
    friend class guiActor;
    friend class guiStartupProcessor;
    friend class mduGSwitchModuleProcessor;

public:

    /// Callback signature for method to be called when module load completes
    typedef void (*CBProc)(		///< Callback procedure.
        void*,		///< Client data.
        bool 		///< Callback data. load success flag
        );
    // Public Interface to find the singleton instance of this Role
    static mduGModuleManagerRole* Instance();

    // Constructor and destructor:

    ~mduGModuleManagerRole();

    static void Finalize();

private:

    // Copy constructor and operators with no definitions:

    mduGModuleManagerRole(const mduGModuleManagerRole&);
    mduGModuleManagerRole& operator=(const mduGModuleManagerRole&);
    int operator==(const mduGModuleManagerRole&) const;
    int operator!=(const mduGModuleManagerRole&) const;

public:

    // Interface for module management:

    QString GetCurrentModule() const;

    int DeactivateCurrentModule();

    // Switch the GUI module to the
    // specified module.
    int	SetCurrentModule(QString moduleName);

    QString GetKernelInitializationCommand(QString moduleName) const;

    // array index (0 based)
    cowListString ModuleNames() const { return moduleNames; }

private:

    // Methods for module management:

    // used internally
    // array index (0 based)
    int ActivateModule(int);

    // returns 0 if module is already loaded
    // return 1 if the module is loaded as a
    // result of this call.
    int LoadModule(QString);

    // array index (0 based)
    int DeactivateModule(const int);

    // array index (0 based)
    int TerminateModule(const int);


    //  private method called by actor to load/delete modules
    void DeleteModules();

    ///< Callback to module load done
    ///< Client data.
    void LoadModules(CBProc cb,	void* cbData);

    void LoadModulePlugins();
    // Static members:

    static const int  autoTerminate;	// terminate module upon deactivation
    static const char* dsoSuffix;	// DSO name suffix


    static mduGModuleManagerRole* theInstance;  // singleton
    mduGModuleManagerRole();                 // Constructor

    // CmdDone method imp[lementation
    void cmdContinue();


    // Members:

    SAMModuleGui* oldModule;	// 88, 11 pointer to old module

    mduGModuleLoaderSAM** moduleDsosSAM; // 96, 12 module GUI DSO objects
    int	currentIndex;	// 104, 26 array index of current module GUI
                        // during a switch module operation

    class mduGJobClient : public mduGKerClntBase
    {
    public:

        // constructor/destructor

        mduGJobClient(mduGModuleManagerRole* role);

        ~mduGJobClient();

    private:

        //  Reply methods inherited from ReturnMethods


        // copy and assignment not provided
        mduGJobClient(const mduGJobClient&);
        mduGJobClient& operator=(const mduGJobClient&);

        mduGModuleManagerRole* myRole;
    };

    mduGJobClient* proxy; // 112, 14
    /// Callback module load.
    CBProc loadDoneProc; // 120, 15
    void* loadDoneProcData; // 128, 16

    int NameToIndex(QString name) const;
    cowListString moduleNames; // 136
    QString initCmd; // 168, 21; 176, 22

};

#endif  // #ifdef mduGModuleManagerRole_h