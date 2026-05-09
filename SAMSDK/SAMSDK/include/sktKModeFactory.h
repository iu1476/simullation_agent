/* -*- mode: c++ -*- */
#ifndef sktKModeFactory_h
#define sktKModeFactory_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCModeFactory.h>
#include <QString>

//
// Constants
//

//
// Class definition
//

class sktKModeFactory : public modCModeFactory
{
public:

    // Access, Destructor
    sktKModeFactory();
    ~sktKModeFactory() {};

    //
    // The meat of the object. This method will create 
    // modes based on a name.
    //
    modCMode* MakeProcedure(const QString&) const;

};

#endif  // #ifdef sktKModeFactory_h