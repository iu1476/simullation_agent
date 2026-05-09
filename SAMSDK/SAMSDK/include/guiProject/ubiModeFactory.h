/* -*- mode: c++ -*- */
#ifndef ubiModeFactory_h
#define ubiModeFactory_h
//
// File Name: ubiModeFactory.h
// 
// Description:
//

#ifdef InterfacePragma
#pragma interface
#endif

// Begin Local Includes

#include <modGModeFactory.h>


// Forward declarations

class modGMode;

class QString;

// Class definition

class ubiModeFactory : public modGModeFactory
{
public:
    // Constructor, Destructor

    ubiModeFactory();
    ~ubiModeFactory();

private:

    // Copy constructor and operators with no definitions:

    ubiModeFactory(const ubiModeFactory&);
    ubiModeFactory& operator=(const ubiModeFactory&);
    int operator==(const ubiModeFactory&) const;
    int operator!=(const ubiModeFactory&) const;

public:

    // Methods for creating modes based on the given names and data

    // mode name
    // data for the form mode
    modGStepForm* MakeStepForm(const QString&, const omuPrimTuple&);

    // Methods for creating modes based on the given names and data:
    // mode name
    modGMode* MakeForm(const QString&);

    virtual bool CanMakeForm(const QString&);
    // Interface for data access:
private:
};

#endif  // #ifdef ubiModeFactory_h