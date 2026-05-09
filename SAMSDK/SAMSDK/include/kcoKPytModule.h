/* -*- mode: c++ -*- */
#ifndef kcoKPytModule_h
#define kcoKPytModule_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kcoKPytModule.h
// 
// Description: Loads up the symbolic constants for the constraints
//

// Includes

// Begin local includes

#include <pyoModule.h>

// Forward declarations

// Class definition

class kcoKPytModule : public pyoModule
{
  public:

    kcoKPytModule();
   ~kcoKPytModule();

   virtual void DefineConstants();
};

#endif  // #ifdef kcoKPytModule_h
