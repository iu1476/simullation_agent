/* -*- mode: c++ -*- */
#ifndef dgbKModeFactory_h
#define dgbKModeFactory_h

//
// Begin Local Includes
//

#include <modCModeFactory.h>

//
// Class definition
//
class dgbKModeFactory : public modCModeFactory
{
public:

    /// Constructor.
    dgbKModeFactory();

    /// Creates a procedure mode based on the given name.
    modCMode* MakeProcedure(const QString& modeName) const;
};

#endif  // #ifdef dgbKModeFactory_h