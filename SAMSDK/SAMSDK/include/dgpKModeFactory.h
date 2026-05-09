/* -*- mode: c++ -*- */
#ifndef dgpKModeFactoryh
#define dgpKModeFactoryh

//
// SECTION: System includes
//

//
// Begin Local Includes
//

#include <modCModeFactory.h>

//
// SECTION: Class definition
//

class dgpKModeFactory : public modCModeFactory
{
public:
    // Access, Destructor 

    dgpKModeFactory();
    ~dgpKModeFactory() {};

    // Method for creating a procedure mode based on the given name
    modCMode *MakeProcedure( const QString &modeName ) const;
};

#endif  // #ifdef dgpKModeFactoryh


