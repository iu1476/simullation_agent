/* -*- mode: c++ -*- */
#ifndef edtKModeFactory_h
#define edtKModeFactory_h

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
class asoKSceneManager;

//
// Class definition
//

class edtKModeFactory : public modCModeFactory
{
public:
    // Constructors, Destructor

    edtKModeFactory();

    ~edtKModeFactory();

    // Methods for creating modes based on the given names

    modCMode* MakeProcedure(const QString&) const;

private:


};

#endif  // #ifdef edtKModeFactory_h