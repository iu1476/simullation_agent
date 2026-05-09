/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: asoKPytModule.h
// 
// Description:
//
//     
//

#ifndef asoKPytModule_h
#define asoKPytModule_h

//
// Begin Local Includes
//
#include <pyoModule.h>

// Forward Declarations
class omuArguments;

//
// Class definition
//

class asoKPytModule : public pyoModule
{
public:
    // Constructors, Destructor

    asoKPytModule();
    ~asoKPytModule();

    virtual void DefineConstants();

    omuPrimitive* LeafFromInstance(omuArguments&);
    omuPrimitive* LeafFromInstElemLabels(omuArguments&);
    omuPrimitive* LeafFromInstNodeLabels(omuArguments&);
    omuPrimitive* MapScene(omuArguments& args);
    omuPrimitive* UnmapScene(omuArguments& args);
};

#endif  // #ifdef asoKPytModule_h