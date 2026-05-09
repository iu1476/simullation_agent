/* -*- mode: c++ -*- */
#ifndef kcoKCouplingIntObj_h
#define kcoKCouplingIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kcoKCouplingIntObj.h
//
// Description:  Couplingd contact interface objects.
//

// Includes

// Forward declarations 

// Begin Local Includes

#include <kcoKConstraintIntObj.h>
#include <kcoCCoupling.h>

///////////////////////////////////////////////////////////////////////////////

class kcoKCouplingIntObj : public kcoKConstraintIntObj
{
public:

    kcoKCouplingIntObj(const kcoKConstraintShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char* TypeName();

    // Methods

    omuPrimitive* SetParameters(omuArguments&);

    // Non-propagating members

    omuPrimitive* GetSurface() const;
    omuPrimitive* GetRefPoint() const;
    omuPrimitive* GetInfluenceRadius() const;
    omuPrimitive* GetCouplingType() const;
    omuPrimitive* GetCsys() const;
    omuPrimitive* GetU1() const;
    omuPrimitive* GetU2() const;
    omuPrimitive* GetU3() const;
    omuPrimitive* GetUR1() const;
    omuPrimitive* GetUR2() const;
    omuPrimitive* GetUR3() const;
    omuPrimitive* GetWeightingMethod() const;

    // Helper functions
    static void ReadDatumCsys(omuArguments&, basMdb&, const QString&, dtmCDatumRef&);

private:

    void SetCouplingMethodsMembers();

    static omuInterfaceObj::methodTable couplingdMethods[2];
    static omuInterfaceObj::memberTable couplingdMembers[13];
};
#endif  // #ifdef kcoKCouplingIntObj_h