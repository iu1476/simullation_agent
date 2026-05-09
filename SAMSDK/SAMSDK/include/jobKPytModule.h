/* -*- mode: c++ -*- */
#ifndef jobKPytModule_h
#define jobKPytModule_h

// Begin Local Includes
#include <omiSingleton.h>
#include <pyoModule.h>

class omuPrimitive;
class omuArguments;

class jobKPytBaseModule : public pyoModule
{
public:
    jobKPytBaseModule();

    virtual void DefineConstants();

    omuPrimitive* ModelJob(omuArguments& args);
};
// End intermediate class


// Class definition
class jobKPytModule : 
    public jobKPytBaseModule,
    public omiSingleton<jobKPytModule>
{
    friend class omiSingleton<jobKPytModule>;
public:
    // Constructors, Destructor

    jobKPytModule();
    ~jobKPytModule();

    void Initialize();
};

#endif  // #ifdef jobKPytModule_h