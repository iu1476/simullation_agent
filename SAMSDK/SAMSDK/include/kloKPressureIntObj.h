/* -*- mode: c++ -*- */
#ifndef kloKPressureIntObj_h
#define kloKPressureIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kloKPressureIntObj.h
//
// Description:  Pressure interface object.
//

// Includes

// Begin Local Includes
#include <kloKLoadIntObj.h>
#include <kloCPressure.h>
// Forward declarations

// Class definition

class kloKPressureIntObj : public kloKLoadIntObj
{
public:
    kloKPressureIntObj();
    kloKPressureIntObj(const kloKLoadShortcut& );

    virtual omuPrimitive* Copy() const;

    // Hooks from the base class
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad & load, kloCLoadState & state,bool beingCreated);

    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad & load,kloCLoadState & state, bool beingCreated, const QString& modName);

    // Members
    omuPrimitive* GetDistribution() const;
    omuPrimitive* GetReferencePoint() const;
    omuPrimitive* GetField() const;
    static const char *TypeName(void) { return kloCPressure::constructorCmd(); }
    virtual void ReadRegion(omuArguments& args, const QString &modelName,
                            kloCLoad& load);
    void ReadOptionalRegion(omuArguments& args, const QString &modName,
                            kloCPressure& );

private:
    void SetMethodsMembers();

    //# Fix the numbers in this list
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

class kloKPressureStateIntObj : public kloKLoadStateIntObj
{
public:
    kloKPressureStateIntObj(const kloKLoadShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // Members
    omuPrimitive* GetMagnitude() const;
    omuPrimitive* GetMagnitudeState() const;
    omuPrimitive* GetHZero() const;
    omuPrimitive* GetHZeroState() const;
    omuPrimitive* GetHReference() const;
    omuPrimitive* GetHReferenceState() const;

    static const char *TypeName(void)
        { return kloCPressureState::pythonTypeName(); }

private:
    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

#endif
/* #ifdef kloKPressureIntObj_h */
