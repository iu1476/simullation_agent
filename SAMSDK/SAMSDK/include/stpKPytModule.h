/* -*- mode: c++ -*- */
#ifndef stpKPytModule_h
#define stpKPytModule_h

//
// Begin Local Includes
//
#include <pyoModule.h>

//
// Class definition
//

class stpKPytModule : public pyoModule
{
  public:
    // Constructors, Destructor

    stpKPytModule();
    ~stpKPytModule();

    virtual void DefineConstants();

};

#endif  // #ifdef stpKPytModule_h
