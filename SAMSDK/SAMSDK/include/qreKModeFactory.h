/* -*- mode: c++ -*- */
#ifndef qreKModeFactory_h
#define qreKModeFactory_h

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
class QString;

//
// Class definition
//

class qreKModeFactory : public modCModeFactory
{
public:
    // Access, Destructor

    qreKModeFactory();

    ~qreKModeFactory() {};

    // Method for creating a procedure mode based on the given name

    modCMode* MakeProcedure(const QString&) const;

};

#endif  // #ifdef qreKModeFactory_h