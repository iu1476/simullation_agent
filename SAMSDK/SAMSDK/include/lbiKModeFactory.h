#ifndef lbiKModeFactory_h
#define lbiKModeFactory_h
/* -*- mode: c++ -*- */
// File Name: lbiKModeFactory.h
//
// Description:
//
//
#ifdef InterfacePragma
#pragma interface
#endif

// Begin Local Includes
#include <modCModeFactory.h>

// Forward declarations
class modCMode;
class QString;
class asoKSceneManager;

// Class definition
class lbiKModeFactory : public modCModeFactory
{
public:
    lbiKModeFactory(asoKSceneManager*);
    lbiKModeFactory();
    ~lbiKModeFactory() {};

    // Method for creating a procedure mode based on the given name
    modCMode* MakeProcedure(const QString&) const;
    // Scene manager used by some procedures to update the display
    // when an assembly is created.
    asoKSceneManager* sceneManager;
};

#endif  // #ifdef lbiKModeFactory_h