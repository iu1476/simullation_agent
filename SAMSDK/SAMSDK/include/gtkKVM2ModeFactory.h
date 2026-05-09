/* -*- mode: c++ -*- */
#ifndef gtkKVM2ModeFactory_h
#define gtkKVM2ModeFactory_h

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

class gtkKVM2ModeFactory : public modCModeFactory
{
public:

    gtkKVM2ModeFactory();
    ~gtkKVM2ModeFactory();

    // Method for creating a procedure mode based on the given name

    modCMode* MakeProcedure(const QString&) const;
};


#endif  // #ifdef gtkKVM2ModeFactory_h