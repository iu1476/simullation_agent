/* -*- mode: c++ -*- */
#ifndef sctKSectionModule_h
#define sctKSectionModule_h

//
// Includes
//

// Begin local includes

#include <mduKModule.h>


//
// forward declarations
//

class ptsKScene;
class sctKPartCmd;
class smgSceneManager;

//
// Class definition
//

class sctKSectionModule : public mduKModule
{

public:

    // Constructor and destructor:

    sctKSectionModule();
    ~sctKSectionModule();

private:

    // Copy constructor and assignment operator with no definitions:

    sctKSectionModule(const sctKSectionModule&);
    sctKSectionModule& operator=(const sctKSectionModule&);

public:

    // Interface for module management:

    void Initialize();
    void New();

    // Interface for accessing the singleton class object:

    static sctKSectionModule& Module() { return (*theModule); }

    // Interface for accessing the part command object:

    sctKPartCmd& GetPartCmd() { return *partCmd; }

    // Interface for accessing the scene information of the module:

    smgSceneManager* GetSceneManager();
    ptsKScene& GetCurrentScene();

private:

    // Static member:

    static sctKSectionModule* theModule;	// the singleton class object

    // Members:
    sctKPartCmd* partCmd;

};


#endif  // #ifdef sctKSectionModule_h