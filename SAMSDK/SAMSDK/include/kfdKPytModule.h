/* -*- mode: c++ -*- */
#ifndef kfdKPytModule_h
#define kfdKPytModule_h

// Begin local includes
#include <pyoModule.h>

// Forward declarations

class kfdKPytModule : public pyoModule
{
public:
    kfdKPytModule();
   ~kfdKPytModule();

    virtual void DefineConstants();
};

#endif  // #ifdef kfdKPytModule_h
