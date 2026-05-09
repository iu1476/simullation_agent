/* -*- mode: c++ -*- */
#ifndef lbiKPytModule_h
#define lbiKPytModule_h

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

class lbiKPytModule : public pyoModule
{
public:
    // Constructors, Destructor

    lbiKPytModule();
    ~lbiKPytModule();

    virtual void DefineConstants();

private:
    lbiKViewFragment* viewFrag;

};

#endif  // #ifdef lbiKPytModule_h