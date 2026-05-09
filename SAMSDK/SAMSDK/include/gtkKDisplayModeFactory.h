/* -*- mode: c++ -*- */
#ifndef gtkKDisplayModeFactory_h
#define gtkKDisplayModeFactory_h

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

class gtkKDisplayModeFactory : public modCModeFactory
{
public:

    gtkKDisplayModeFactory();
    ~gtkKDisplayModeFactory();

    // Method for creating a procedure mode based on the given name

    modCMode* MakeProcedure(const QString&) const;

};


#endif  // #ifdef gtkKDisplayModeFactory_h