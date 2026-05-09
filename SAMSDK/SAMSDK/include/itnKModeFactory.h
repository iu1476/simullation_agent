/* -*- mode: c++ -*- */

#ifndef itnKModeFactory_h
#define itnKModeFactory_h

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

class itnKModeFactory : public modCModeFactory
{
  public:
    // Constructor, Destructor

    itnKModeFactory(asoKSceneManager* ) ;
    itnKModeFactory() ;

    ~itnKModeFactory() {};

    // Method for creating a procedure mode based on the given name

    modCMode *MakeProcedure(const QString &) const;
    asoKSceneManager *sceneManager;

};

#endif  // #ifdef itnKModeFactory_h
