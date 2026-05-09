/* -*- mode: c++ -*- */
#ifndef anmKPytModule_h
#define anmKPytModule_h

//
// Includes
//

// begin local includes

#include <pyoModule.h>

//
// Forward declarations
//

//
// Class definition
//


class anmKPytModule : public pyoModule
{
public:
    anmKPytModule();
    ~anmKPytModule();
    virtual void DefineConstants();

private:

};

#endif  // #ifdef anmKPytModule_h