/* -*- mode: c++ -*- */
#ifndef prfKProfileModule_h
#define prfKProfileModule_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: prfKProfileModule.h
//
// Description:
//
//    This class, derived from the mduKModule class, is designed for the
//    Section module.
//


//
// Includes
//

// Begin local includes

#include <mduKModule.h>


//
// forward declarations
//

//class kbpKModelFragment; 
//class ptsKScene;
//class sctKPartCmd;
class smgSceneManager;
//class kbpKPytModule;


//
// Class definition
//

class prfKProfileModule : public mduKModule
{

public:

    // Constructor and destructor:
    prfKProfileModule();
    ~prfKProfileModule();

private:

    // Copy constructor and assignment operator with no definitions:
    prfKProfileModule(const prfKProfileModule&);
    prfKProfileModule& operator=(const prfKProfileModule&);

public:

    // Interface for module management:

    void Initialize();
    void New();

    // Interface for accessing the singleton class object:

    static prfKProfileModule& Module() { return (*theModule); }

    // Interface for accessing the part command object:

    //sctKPartCmd & GetPartCmd()  { return *partCmd; }

    // Interface for accessing the scene information of the module:

    smgSceneManager* GetSceneManager();
    //ptsKScene& GetCurrentScene();

private:

    // Static member:

    static prfKProfileModule* theModule;	// the singleton class object

    // Members:

    // kbpKModelFragment* profileModelFragment;
    // kbpKPytModule* profilePytFragment;
    // sctKPartCmd* partCmd;

};

#endif  // #ifdef prfKProfileModule_h