/* -*- mode: c++ -*- */
#ifndef visKModeFactory_h
#define visKModeFactory_h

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

class visKModeFactory : public modCModeFactory
{
public:
    // Constructor, Destructor
    visKModeFactory();
    ~visKModeFactory() {};

    // Method for creating a procedure mode based on the given name
    modCMode* MakeProcedure(const QString&) const;

private:

};

#endif  // #ifdef visKModeFactory_h