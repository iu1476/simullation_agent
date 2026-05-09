/* -*- mode: c++ -*- */
#ifndef itnKPytModule_h
#define itnKPytModule_h

//
// Begin Local Includes
//
#include <pyoModule.h>

//
// Class definition
//

class itnKPytModule : public pyoModule
{
public:
    // Constructors, Destructor

    itnKPytModule();
    ~itnKPytModule();

    virtual void DefineConstants();

};

#endif  // #ifdef itnKPytModule_h