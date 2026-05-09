/* -*- mode: c++ -*- */
#ifndef lbcKPytModule_h
#define lbcKPytModule_h

//
// Begin Local Includes
//
#include <pyoModule.h>

//
// SECTION: Forward Declarations
//

class lbiKViewFragment;
//
// Class definition
//

class lbcKPytModule : public pyoModule
{
public:
    // Constructors, Destructor

    lbcKPytModule();
    ~lbcKPytModule();

    virtual void DefineConstants();

private:
    lbiKViewFragment* viewFrag;

};

#endif  // #ifdef lbcKPytModule_h