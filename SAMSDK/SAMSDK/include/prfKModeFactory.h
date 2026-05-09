/* -*- mode: c++ -*- */
#ifndef prfKModeFactory_h
#define prfKModeFactory_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCModeFactory.h>

//
// Forward declarations
//
class modCMode;

//
// Class definition
//

class prfKModeFactory : public modCModeFactory
{
public:
    // Constructors, Destructor

    prfKModeFactory();
    ~prfKModeFactory() {};

    // Method for creating a procedure mode based on the given name

    modCMode* MakeProcedure(const QString&) const;

};

#endif  // #ifdef prfKModeFactory_h