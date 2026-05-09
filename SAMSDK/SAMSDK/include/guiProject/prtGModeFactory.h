#ifndef prtGModeFactory_h
#define prtGModeFactory_h

// Begin Local Includes
#include <modGModeFactory.h>
#include <prtGPartGui.h>

class modGStepForm;
class modCMode;
class prtGPartGui;
class prtGPartGuiData;
class QString;
class prtGPartCreateForm;

class prtGModeFactory : public modGModeFactory
{
public:

    prtGModeFactory(prtGPartGui&);

    ~prtGModeFactory();

    // Methods for creating modes based on the given names and data

    modCMode* MakeProcedure(const QString&) const;
    modGStepForm* MakeStepForm(const QString&, const omuPrimTuple&);
    modGMode* MakeForm(const QString&);
    virtual bool CanMakeForm(const QString&);

private:

    prtGPartGui& gui;
};
#endif  // #ifdef prtGModeFactory_h