/* -*- mode: c++ -*- */
#ifndef asmKPytModule_h
#define asmKPytModule_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: asmKPytModule.h
// 
// Description: Loads up the symbolic constants for the sections
//

// Includes

// Begin local includes

#include <pyoModule.h>

// Forward declarations
class omuArguments;

// Class definition

class asmKPytModule : public pyoModule
{
public:

    asmKPytModule();
    ~asmKPytModule();

    virtual void DefineConstants();
};

#endif  // #ifdef asmKPytModule_h