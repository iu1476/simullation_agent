/* -*- mode: c++ -*- */
#ifndef prpKModeFactory_h
#define prpKModeFactory_h

//
// Includes
//

// Begin Local Includes

#include <modCModeFactory.h>

//
// Forward declarations
//

class modCMode;
class prpKPropertyModule;


//
// Class definition
//

class prpKModeFactory : public modCModeFactory
{

public:

    // Constructor and destructor:
    // Property module
    prpKModeFactory(prpKPropertyModule&);
    ~prpKModeFactory();

    // Interface for creating modes:
    // procedure mode
    // mode name
    modCMode* MakeProcedure(const QString&) const;

private:

    prpKPropertyModule& module;	// Property module

};

#endif  // #ifdef prpKModeFactory_h