/* -*- mode: c++ -*- */
#ifndef ifbKPytModule_h
#define ifbKPytModule_h

// Begin local includes
#include <pyoModule.h>

// Forward declarations

class ifbKPytModule : public pyoModule
{
public:
    ifbKPytModule();
   ~ifbKPytModule();

    virtual void DefineConstants();
};

#endif  // #ifdef ifbKPytModule_h
