/* -*- mode: c++ -*- */
#ifndef modGModeFactory_h
#define modGModeFactory_h

//
// Begin Local Includes
//
#include <modCModeFactory.h>

//
// Forward Declarations
//

class modGMode;
class modGForm;
class modGStepForm;
class QString;
class omuPrimTuple;

//
// Class definition
//

class modGModeFactory : public modCModeFactory
{
public:
    //
    // Destructor.
    //
    virtual ~modGModeFactory();

    //  These virtual methods create and install dialog boxes through their
    //  accompanying forms.  The base implementation assumes the module is not
    //  creating any dialog boxes.  If it does it will redefine the MakeForm()
    //  and/or MakeStepForm() methods.  The module must also set the mode
    //  factory otherwise the dialog method impl will not be able to use it to
    //  create the dialog.
    //

    // mode name
    virtual modGMode* MakeForm(const QString&);

    // mode name
    // data for the form mode
    virtual modGStepForm* MakeStepForm(const QString&, const omuPrimTuple&);

    void DestroyForm(modGForm*);

    virtual bool CanMakeForm(const QString&);

    void Activate() { active = true; }
    void Deactivate() { active = false; }

protected:
    //
    // simple implementation of the constructor.
    // this object should not be instantiated.
    //
    modGModeFactory() :active(false) {};
    bool active;

};


#endif  // #ifdef modGModeFactory_h