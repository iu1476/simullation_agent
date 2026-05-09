/* -*- mode: c++ -*- */
#ifndef stpKModeFactory_h
#define stpKModeFactory_h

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

class stpKModeFactory : public modCModeFactory
{
public:
    // Constructor, Destructor

    stpKModeFactory(asoKSceneManager* smgr);
    ~stpKModeFactory() {};

    // Method for creating a procedure mode based on the given name

    modCMode* MakeProcedure(const QString&) const;
    asoKSceneManager* sceneManager;

};

#endif  // #ifdef stpKModeFactory_h