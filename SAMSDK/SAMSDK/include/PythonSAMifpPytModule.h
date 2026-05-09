/* -*- mode: c++ -*- */
#ifndef PythonSAMifpPytModule_h
#define PythonSAMifpPytModule_h

// Includes

// Begin local includes

#include <pyoModule.h>

// Class definition

class PythonSAMifpPytModule : public pyoModule
{
public:

    PythonSAMifpPytModule();
    ~PythonSAMifpPytModule();

    virtual void DefineConstants();

    omuPrimitive* InputFile(omuArguments& args);
};

#endif  // #ifdef PythonSAMifpPytModule_h
