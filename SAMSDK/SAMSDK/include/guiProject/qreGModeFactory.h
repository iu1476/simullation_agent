/* -*- mode: c++ -*- */
#ifndef qreGModeFactory_h
#define qreGModeFactory_h

//
// Includes
//

// Begin Local Includes
#include <modGModeFactory.h>

//
// Forward declarations
//
class modGMode;
class modGStepForm;
class modCMode;
class qreGQueryToolsetGui;

//
// Class definition
//
class qreGModeFactory : public modGModeFactory
{
    friend class qreGQueryToolsetGui;

private:
    // Constructor
    qreGModeFactory(qreGQueryToolsetGui*);

public:
    // Destructor:
    ~qreGModeFactory();

    // Methods for creating modes based on the given names and data:
    modCMode* MakeProcedure(const QString&) const;

    modGMode* MakeForm(const QString&);	// mode name

    // mode name
    // data for the form mode
    modGStepForm* MakeStepForm(const QString&, const omuPrimTuple&);

    virtual bool CanMakeForm(const QString&);

private:

    // Data members
    qreGQueryToolsetGui* toolsetGui;
};

#endif  // #ifdef qreGModeFactory_h