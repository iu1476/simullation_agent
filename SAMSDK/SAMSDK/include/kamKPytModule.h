/* -*- mode: c++ -*- */
#ifndef kamKPytModule_h
#define kamKPytModule_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kamKPytModule.h
// 
// Description: Loads up the symbolic constants for the amplitudes
//

// Includes

// Begin local includes

#include <pyoModule.h>

// Forward declarations

// Class definition

class kamKPytModule : public pyoModule
{
public:

    kamKPytModule();
    ~kamKPytModule();

    virtual void DefineConstants();
};

#endif  // #ifdef kamKPytModule_h