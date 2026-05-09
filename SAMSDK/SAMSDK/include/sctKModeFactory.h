/* -*- mode: c++ -*- */
#ifndef sctKModeFactory_h
#define sctKModeFactory_h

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

class sctKModeFactory : public modCModeFactory
{
public:
    // Constructors, Destructor

    sctKModeFactory();
    ~sctKModeFactory() {};

    // Method for creating a procedure mode based on the given name

    modCMode* MakeProcedure(const QString&) const;

};

#endif  // #ifdef sctKModeFactory_h