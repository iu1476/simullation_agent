/* -*- mode: c++ -*- */
#ifndef kseKPytModule_h
#define kseKPytModule_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kseKPytModule.h
// 
// Description: Loads up the symbolic constants for the sections
//

// Includes

// Begin local includes

#include <pyoModule.h>

// Forward declarations
class omuArguments;

// Class definition

class kseKPytModule : public pyoModule
{
  public:

    kseKPytModule();
   ~kseKPytModule();

   virtual void DefineConstants();

    omuPrimitive* SectionLayer( omuArguments& arg );
    omuPrimitive* LayerProperties( omuArguments& args );
    omuPrimitive* mdbPlyStackPlot( omuArguments& args );

};

#endif  // #ifdef kseKPytModule_h
