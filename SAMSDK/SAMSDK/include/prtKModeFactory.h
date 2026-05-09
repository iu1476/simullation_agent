/* -*- mode: c++ -*- */
#ifndef prtKModeFactory_h
#define prtKModeFactory_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//
#include <modCModeFactory.h>
#include <ptsKSceneManager.h>
#include <QString>

//
// Forward declarations
//
class modCMode;

//
// Class definition
//
class prtKModeFactory : public modCModeFactory
{
public:
    // Constructor, Destructor
    prtKModeFactory(ptsKSceneManager*);
    ~prtKModeFactory() {};

    // Method for creating a procedure mode based on the given name

    modCMode* MakeProcedure(const QString&) const;

private:
    ptsKSceneManager* sm;
};

#endif  // #ifdef prtKModeFactory_h