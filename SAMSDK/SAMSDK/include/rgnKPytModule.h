/* -*- mode: c++ -*- */
#ifndef rgnKPytModule_h
#define rgnKPytModule_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <pyoModule.h>
//
// Forward Declarations
//

//
// Constants
//

//
// Class definition
//

class rgnKPytModule : public pyoModule
{
public:
    // Constructors, Destructor

    rgnKPytModule();
    ~rgnKPytModule();

    virtual void DefineConstants();
    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    omuPrimitive* Region(omuArguments& args);
};


#endif  // #ifdef rgnKPytModule_h