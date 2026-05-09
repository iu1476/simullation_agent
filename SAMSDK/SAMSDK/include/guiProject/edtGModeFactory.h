/* -*- mode: c++ -*- */
#ifndef edtGModeFactory_h
#define edtGModeFactory_h

// Begin Local Includes
#include <modGModeFactory.h>

//
// Forward declarations
//

class edtGEditNodesForm;
class edtGWarningForm;
class modGMode;


//
// Class definition
//

class edtGModeFactory : public modGModeFactory
{
    friend class edtGEditMeshToolsetGui;

    // Class Interface:
public:
    // Destructor:
    ~edtGModeFactory();

private:

    // Constructor:
    edtGModeFactory();

public:
    // Methods for creating modes based on the given names and data:
    modGMode* MakeForm(const QString& formName);
    modGStepForm* MakeStepForm(const QString& formName, const omuPrimTuple& initVals);
    virtual bool  CanMakeForm(const QString&);

};

#endif  // #ifdef edtGModeFactory_h