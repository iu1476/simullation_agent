/* -*- mode: c++ -*- */
#ifndef skcKModeFactory_h
#define skcKModeFactory_h

//
// Begin Local Includes
//
#include <QString>
#include <modCModeFactory.h>

//
// Constants
//

//
// Class definition
//

class skcKModeFactory : public modCModeFactory
{
public:

    // Access, Destructor
    skcKModeFactory();
    ~skcKModeFactory() {};

    //
    // The meat of the object. This method will create 
    // modes based on a name.
    //
    modCMode* MakeProcedure(const QString&) const;

};

#endif  // #ifdef skcKModeFactory_h