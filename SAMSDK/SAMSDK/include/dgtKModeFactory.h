/* -*- mode: c++ -*- */
#ifndef dgtKModeFactory_h
#define dgtKModeFactory_h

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

class dgtKModeFactory : public modCModeFactory
{
public:
    // Access, Destructor 

    dgtKModeFactory();
    ~dgtKModeFactory() {};

    // Method for creating a procedure mode based on the given name
    modCMode* MakeProcedure(const QString& modeName) const;

};

#endif  // #ifdef dgtKModeFactory_h