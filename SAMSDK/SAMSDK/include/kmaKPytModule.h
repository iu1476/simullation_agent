/* -*- mode: c++ -*- */
#ifndef kmaKPytModule_h
#define kmaKPytModule_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kmaKPytModule.h
// 
// Description: Loads up the symbolic constants for the materials
//

// Includes

// Begin local includes

#include <pyoModule.h>

// Forward declarations
class omuArguments;

// Class definition

class kmaKPytModule : public pyoModule
{
public:

    kmaKPytModule();
    ~kmaKPytModule();

    virtual void DefineConstants();

    omuPrimitive* UniaxialTestData(omuArguments& arg);
    omuPrimitive* BiaxialTestData(omuArguments& arg);
    omuPrimitive* PlanarTestData(omuArguments& arg);

};

#endif  // #ifdef kmaKPytModule_h