/* -*- mode: c++ -*- */
#ifndef skmKPytModule_h
#define skmKPytModule_h

//
// Begin Local Includes
//
#include <pyoModule.h>

// Forward Declarations
class omuArguments;


//
// Class definition
//

class skmKPytModule : public pyoModule
{
public:
    // Constructors, Destructor
    skmKPytModule(pyoModule* newSketcher);
    ~skmKPytModule();

    virtual void DefineConstants();

    // The following functions are used in debugging the assembly module.

};

#endif  // #ifdef skmKPytModule_h