/* -*- mode: c++ -*- */
#ifndef ifrPytModule_h
#define ifrPytModule_h

// Forward declarations

class omuArguments;

// Includes

// Begin local includes

#include <pyoModule.h>

// Class definition

class ifrPytModule : public pyoModule
{
public:

    ifrPytModule();
    virtual ~ifrPytModule();

    virtual void DefineConstants();

    omuInterfaceObj* InputFile(omuArguments&) const; // Parse input file
    omuInterfaceObj* InputFileWithKeywords(omuArguments&) const; // for the Converter
    omuInterfaceObj* _makeKeyword(omuArguments&) const; // for qa
private:

    ifrPytModule(const ifrPytModule&);
    ifrPytModule& operator=(const ifrPytModule&);
};

#endif  // #ifdef ifrPytModule_h