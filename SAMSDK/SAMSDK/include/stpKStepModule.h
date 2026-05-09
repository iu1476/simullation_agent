/* -*- mode: c++ -*- */
#ifndef stpKStepModule_h
#define stpKStepModule_h

// Includes

// Begin local includes

#include <mduKModule.h>

// Forward declarations

class korKStepFragment;
class korKModelFragment;
class korKPytModule;
class asoKScene;
class kadKStepFragment;
class kadKModelFragment;
class kadKPytModule;

// Class definition

class stpKStepModule : public mduKModule
{
public:

    // Constructor and destructor:
    stpKStepModule();
    ~stpKStepModule();

    static stpKStepModule* Module() { return theModule; }

public:

    // General interface for the module:
    virtual void Initialize(void);
    virtual void New();        // respond to New menupick and reinit held state

    // Interface for access to the scene information:
    // current scene
    asoKScene* GetCurrentScene();

private:

    // Copy constructor and operators with no definitions:

    stpKStepModule(const stpKStepModule&);
    stpKStepModule& operator=(const stpKStepModule&);
    int operator==(const stpKStepModule&) const;
    int operator!=(const stpKStepModule&) const;

private:

    // Static member:

    static stpKStepModule* theModule;  // the sole object of this class

    korKStepFragment* outputFragment;
    korKModelFragment* outputModelFragment;
    korKPytModule* outputPytModule;

    kadKStepFragment* adaptiveStepFragment;
    kadKModelFragment* adaptiveModelFragment;
    kadKPytModule* adaptivePytModule;
};

#endif  // #ifdef stpKStepModule_h