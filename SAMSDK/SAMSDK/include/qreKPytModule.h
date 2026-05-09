/* -*- mode: c++ -*- */
#ifndef qreKPytModule_h
#define qreKPytModule_h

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

class qreKPytModule : public pyoModule
{
public:
    // Constructors, Destructor
    qreKPytModule();
    ~qreKPytModule();

    virtual void DefineConstants();
    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;
};

#endif  // #ifdef qreKPytModule_h