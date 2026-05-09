/* -*- mode: c++ -*- */
#ifndef sctKPytModule_h
#define sctKPytModule_h

//
// Begin Local Includes
//
#include <pyoModule.h>

//
// Class definition
//

class sctKPytModule : public pyoModule
{
public:
    // Constructors, Destructor

    sctKPytModule();
    ~sctKPytModule();

    virtual void DefineConstants();

};

#endif  // #ifdef sctKPytModule_h