/* -*- mode: c++ -*- */
#ifndef mgnGModeFactory_h
#define mgnGModeFactory_h

//
// Begin Local Includes
//
#include <modGModeFactory.h>
//
// Forward declarations
//
class modGStepForm;
class modCMode;
class QString;

//
// Class definition
//

class mgnGModeFactory : public modGModeFactory
{
public:
    // Constructors, Destructor

    mgnGModeFactory();
    ~mgnGModeFactory();

    // Methods for creating modes based on the given names and data
    modCMode* MakeProcedure(const QString&) const;
    modGStepForm* MakeStepForm(const QString&, const omuPrimTuple&);
    modGMode* MakeForm(const QString&);
    virtual bool CanMakeForm(const QString&);

private:
    modGStepForm* formList[15];
    int numForms;
};

#endif  // #ifdef mgnGModeFactory_h