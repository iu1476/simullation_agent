/* -*- mode: c++ -*- */
#ifndef jobKModeFactory_h
#define jobKModeFactory_h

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
class jobKModeFactory : public modCModeFactory
{
public:
    // Constructor, Destructor

    jobKModeFactory(asoKSceneManager* sceneMgr);
    jobKModeFactory();
    ~jobKModeFactory() {};

    // Method for creating a procedure mode based on the given name

    modCMode* MakeProcedure(const QString&) const;
    asoKSceneManager* sceneManager; // 8, 1

};

#endif  // #ifdef jobKModeFactory_h