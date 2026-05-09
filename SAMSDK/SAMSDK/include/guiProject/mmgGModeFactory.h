/* -*- mode: c++ -*- */
#ifndef mmgGModeFactory_h
#define mmgGModeFactory_h

//
// Begin Local Includes
//
#include <modGModeFactory.h>
#include <omiSingleton.h>
#include <cowMap.h>
#include <cowList.h>
#include <QString>


//
// Forward declarations
//
class modGStepForm;
class omuPrimTuple;

// list typedefs
typedef modGModeFactory* factoryP;
COWLIST_ITER_DECL(factoryP, FactoryListType)
COWMAP_ITER_DECL(QString, FactoryListType, Fac2FactoryMap)

//
// Class definition
//

class mmgGModeFactory : public modGModeFactory, public omiSingleton<mmgGModeFactory>
{
    friend class omiSingleton<mmgGModeFactory>;

public:

    // Methods for creating modes based on the given names and data

    modGStepForm* MakeStepForm(const QString&, const omuPrimTuple&);

    // mode name
    modGMode* MakeForm(const QString&);

    virtual bool CanMakeForm(const QString&);

    // mode name
    virtual modCMode* MakeProcedure(const QString&) const;

    void RegisterFactory(QString _facTag, factoryP _fact);

    // 
    // There is a static mapping table defined by this class, it must
    // be initialize and finalized through the facility's initialize and
    // finalize function.
    //
    static void Finalize();

private:
    mmgGModeFactory();
    modGStepForm* warningForm;
    modGStepForm* modelessWarningForm;
    modGStepForm* assemblyWarningForm;
    modGStepForm* deleteMeshWarningForm;
    modGStepForm* dontShowAgainWarningForm;
    Fac2FactoryMap factoryMap;
};

#endif  // #ifdef mmgGModeFactory_h