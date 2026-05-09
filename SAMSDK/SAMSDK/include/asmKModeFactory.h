// File Name: asmK_ModeFactory.h

#ifndef asmKModeFactory_h
#define asmKModeFactory_h

// Begin local includes

#include <modCModeFactory.h>

// End local includes

class asoKSceneManager;
class modCMode;

class asmKModeFactory : public modCModeFactory
{
public:

    asmKModeFactory(asoKSceneManager* s);

    ~asmKModeFactory() {};

    // Required method to create the mode.
    modCMode* MakeProcedure(const QString&) const;

private:
    asoKSceneManager* sm;

};

#endif  // #ifdef asmKModeFactory_h