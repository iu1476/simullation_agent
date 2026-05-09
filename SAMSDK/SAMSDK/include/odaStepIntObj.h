/* -*- mode: c++ -*- */
#ifndef odaStepIntObj_h
#define odaStepIntObj_h

//
// SECTION: System includes
//

// Begin Local Includes
#include <omuInterfaceObj.h>
#include <odaShortcut.h>
#include <cowCOW.h>
// End Local Includes

//
// SECTION: Forward declarations 
//
class odbStep;
class omuArguments;


//
// SECTION: Class definition
//

class odaStepIntObj : public omuInterfaceObj
{
public:
    odaStepIntObj(const odaShortcut& sc, odbStep&);
    //odaStepIntObj(const QString& odbName, const QString& stepName);
    odaStepIntObj(const odaStepIntObj& copy);
    ~odaStepIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    // Methods on object
    omuPrimitive* SetDefaultDefField(omuArguments& args);
    omuPrimitive* SetDefaultField(omuArguments& args);
    omuPrimitive* CreateFrame(omuArguments& args);
    omuPrimitive* CreateHistoryRegion(omuArguments& args);
    omuPrimitive* CreateLoadCase(omuArguments& args);

    omuPrimitive* GetHistoryRegion(omuArguments& args);
    omuPrimitive* GetFrame(omuArguments& args);

    // Member access methods
    omuPrimitive* GetName();
    omuPrimitive* GetDescription();
    omuPrimitive* GetNumber();
    omuPrimitive* GetNlgeom();
    omuPrimitive* GetDomain();
    omuPrimitive* GetTimePeriod();
    omuPrimitive* GetTotalTime();
    omuPrimitive* GetPreviousStepName();
    omuPrimitive* GetProcedure();

    omuPrimitive* GetFrameCon();
    omuPrimitive* GetHistRegionCon();
    omuPrimitive* GetLoadCaseCon();
    omuPrimitive* GetRetainedEigenModes();
    omuPrimitive* GetRetainedNodalDofs();
    omuPrimitive* GetEliminatedNodalDofs();

    omuPrimitive* GetMass();
    omuPrimitive* GetMassCenter();
    omuPrimitive* GetInertiaAboutCenter();
    omuPrimitive* GetInertiaAboutOrigin();
    omuPrimitive* GetAcousticMass();
    omuPrimitive* GetAcousticMassCenter();

    // Data access

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;


    const omuShortcut& BaseShortcut() const { return shortcut; }
 
private:
    QString odbName; // 8
    QString stepName; // 16
    
    odbStep& _step;//73
    odaShortcut shortcut;
    
};

COWCOW2_DECL(odaStepIntObj, cowVirtual);

#endif  // #ifdef odaStepIntObj_h
