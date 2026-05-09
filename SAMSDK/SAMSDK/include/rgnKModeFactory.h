/* -*- mode: c++ -*- */
#ifndef rgnKModeFactory_h
#define rgnKModeFactory_h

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

class rgnKModeFactory : public modCModeFactory
{
public:
    // Access, Destructor

    rgnKModeFactory();

    ~rgnKModeFactory() {};

    // Method for creating a procedure mode based on the given name

    modCMode* MakeProcedure(const QString&) const;

};

#endif  // #ifdef rgnKModeFactory_h
