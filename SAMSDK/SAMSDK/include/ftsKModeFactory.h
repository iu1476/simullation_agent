/* -*- mode: c++ -*- */
#ifndef ftsKModeFactory_h
#define ftsKModeFactory_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCModeFactory.h>

//
// Class definition
//

class ftsKModeFactory : public modCModeFactory
{
public:
    // Access, Destructor

    ftsKModeFactory();
    ~ftsKModeFactory() {};

    // Method for creating a procedure mode based on the given name

    modCMode* MakeProcedure(const QString&) const;

};

#endif  // #ifdef ftsKModeFactory_h