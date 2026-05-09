/* -*- mode: c++ -*- */
#ifndef eteKModeFactory_h
#define eteKModeFactory_h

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
class edtKFineMeshTestProc;

//
// Class definition
//

class eteKModeFactory : public modCModeFactory
{
public:
    // Constructors, Destructor

    eteKModeFactory();

    ~eteKModeFactory();

    // Methods for creating modes based on the given names

    modCMode* MakeProcedure(const QString&) const;

private:
	//edtKFineMeshTestProc* aFineMeshTestProc;

};

#endif  // #ifdef eteKModeFactory_h