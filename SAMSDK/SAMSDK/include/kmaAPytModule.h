#ifndef kmaAPytModule_h
#define kmaAPytModule_h

// Begin local includes
#include <pyoModule.h>

class kmaAPytModule : public pyoModule
{
public:
    kmaAPytModule();
    ~kmaAPytModule();

    virtual void DefineConstants();
};

#endif