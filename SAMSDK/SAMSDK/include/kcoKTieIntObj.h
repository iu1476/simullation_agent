/* -*- mode: c++ -*- */
#ifndef kcoKTieIntObj_h
#define kcoKTieIntObj_h

//
// Name: kcoKTieIntObj.h
//
// Description:  Tied contact interface objects.
//

// Includes

// Forward declarations

// Begin Local Includes

#include <kcoKConstraintIntObj.h>
#include <kcoCTie.h>


class kcoKTieIntObj: public kcoKConstraintIntObj
{
  public:

    kcoKTieIntObj(const kcoKConstraintShortcut&);
    virtual omuPrimitive* Copy() const;

    static const char *TypeName();

    // Methods

    omuPrimitive* SwapSurfaces(omuArguments&);
    omuPrimitive* SetParameters(omuArguments&);

    // Non-propagating members

    omuPrimitive* GetSlave() const;
    omuPrimitive* GetMaster() const;
    omuPrimitive* GetAdjust() const;
    omuPrimitive* GetPositionToleranceMethod() const;
    omuPrimitive* GetPositionTolerance() const;
    omuPrimitive* GetTieRotations() const;
    omuPrimitive* GetConstraintRatioMethod() const;
    omuPrimitive* GetConstraintRatio() const;
    omuPrimitive* GetConstraintEnforcement() const;
    omuPrimitive* GetThickness() const;

  private:

    void SetTieMethodsMembers();

    static omuInterfaceObj::methodTable tiedMethods[];
    static omuInterfaceObj::memberTable tiedMembers[];
};

#endif  // #ifdef kcoKTieIntObj_h
