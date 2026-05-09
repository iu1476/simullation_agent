/* -*- mode: c++ -*- */
#ifndef odpKPytModule_h
#define odpKPytModule_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <pyoModule.h>

//
// SECTION: Forward Declarations
//

//
// SECTION: Class definition for odpKPytModule
//

class odpKPytModule : public pyoModule
{
public:
    odpKPytModule();
    ~odpKPytModule();

    virtual void DefineConstants();

protected:

private:

};

#endif  // #ifdef odpKPytModule_h