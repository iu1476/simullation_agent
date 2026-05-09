/* -*- mode: c++ -*- */
#ifndef asmKAssemblyModule_h
#define asmKAssemblyModule_h

// Begin local includes

#include <mduKModule.h>

class asoKSessionFragment;

//
// Class definition
//

class asmKAssemblyModule : public mduKModule
{
public:
    asmKAssemblyModule();
    ~asmKAssemblyModule();

    /////////////////////////////
    // Access methods
    static asmKAssemblyModule* Module();

    ///////////////////////////////////////////////
    // Module interface for activation/deactivation
    void Initialize(void);
    void New();         // respond to New menupick and reinit held state

private:
    ///////////////////////////////////////////////
    // Copy constructor and operators with no definitions:
    asmKAssemblyModule(const asmKAssemblyModule&);
    asmKAssemblyModule& operator=(const asmKAssemblyModule&);
    int operator==(const asmKAssemblyModule&) const;
    int operator!=(const asmKAssemblyModule&) const;

public:
    ////////////////////////////////////
    // Stuff that I dont understand.
    // Interface for creating the command glue of the module:
    asoKSessionFragment* GetSessionFragment()
    {
        return sessionFragment;
    }

private:
    static asmKAssemblyModule* theModule;     // the sole object of this class

    ///
    // Pointer to the assembly session fragment.
    //
    asoKSessionFragment* sessionFragment; // 72, 9
};

inline asmKAssemblyModule* asmKAssemblyModule::Module()
{
    return (theModule);
}

#endif  // #ifdef asmKAssemblyModule_h