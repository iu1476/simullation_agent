/* -*- mode: c++ -*- */
#ifndef mduKModuleManagerRole_h
#define mduKModuleManagerRole_h


//
// Includes
//

// Begin local includes
#include <mduKModuleLoader.h>
#include <mduKKerSrvrBase.h>
#include <omiSingleton.h>

//
// Forward declarations
//

class smgSceneManager;

//
// Class definition
//

class mduKModuleManagerRole : 
    public mduKKerSrvrBase,
    public omiSingleton<mduKModuleManagerRole>
{
    friend class kerKernelActor;
    friend class omiSingleton<mduKModuleManagerRole>;
    mduKModuleManagerRole();

    // Copy constructor and operators with no definitions:
    mduKModuleManagerRole(const mduKModuleManagerRole&);
    mduKModuleManagerRole& operator=(const mduKModuleManagerRole&);
    int operator==(const mduKModuleManagerRole&) const;
    int operator!=(const mduKModuleManagerRole&) const;

public:

    ~mduKModuleManagerRole();

    // tell modules to delete their held state and reinitialize
    void NewModule();

    // Interface for module management:

    int	ImportModule(QString);


    // Methods for messages:

    // Interface for data access:

    int	NumberOfLoadedModules() const { return numModules; }

private:

    int	InitializeModule(QString moduleName);

    //  private methods called by actor to manage modules
    void DeleteModules();
    void AddModule(mduKModuleLoader* dso);

    int	numModules;	// 52, 13 number of loaded modules
    mduKModuleLoader** moduleDsos;	// 56, 7 module DSO objects
};


#endif  // #ifdef mduKModuleManagerRole_h