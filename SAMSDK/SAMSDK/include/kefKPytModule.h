/* -*- mode: c++ -*- */
#ifndef kefKPytModule_h
#define kefKPytModule_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kefKPytModule.h
// 
// Description: Loads up the symbolic constants for the amplitudes
//

// Includes

// Begin local includes

#include <pyoModule.h>

// Forward declarations

// Class definition

class kefKPytModule : public pyoModule
{
public:

    kefKPytModule();
    ~kefKPytModule();

    virtual void DefineConstants();
};

#endif  // #ifdef kefKPytModule_h