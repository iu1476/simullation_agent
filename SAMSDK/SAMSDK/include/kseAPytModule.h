#ifndef kseAPytModule_h
#define kseAPytModule_h

// Begin local includes
#include <pyoModule.h>

class kseAPytModule : public pyoModule
{
public:
    kseAPytModule();
    ~kseAPytModule();

    virtual void DefineConstants();

    omuPrimitive* SectionLayer(omuArguments& arg);
    omuPrimitive* LayerProperties(omuArguments& args);
};

#endif