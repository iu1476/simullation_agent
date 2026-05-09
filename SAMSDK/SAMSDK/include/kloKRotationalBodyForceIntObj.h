/* -*- mode: c++ -*- */
#ifndef kloKRotationalBodyForceIntObj_h
#define kloKRotationalBodyForceIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kloKRotationalBodyForceIntObj.h
//
// Description:  RotationalBodyForce interface object.
//

// Includes

// Begin Local Includes
#include <kloKScalarIntObj.h>
#include <kloCRotationalBodyForce.h>

// Forward declarations

// Class definition

class kloKRotationalBodyForceIntObj: public kloKScalarIntObj
{
public:
    kloKRotationalBodyForceIntObj();
    kloKRotationalBodyForceIntObj(const kloKLoadShortcut&);

    virtual omuPrimitive* Copy() const;

    //Methods
    virtual void ReadRegion(omuArguments& args,
        const QString& modelName,
        kloCLoad& load);

    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad & load,kloCLoadState & state,bool beingCreated, const QString& modName);

    // Access Members
    omuPrimitive* GetPickedAxisPt1() const;
    omuPrimitive* GetPickedAxisPt2() const;
    omuPrimitive* GetCoordAxisPt1() const;
    omuPrimitive* GetCoordAxisPt2() const;
    omuPrimitive* GetAxisSelPoint1() const;
    omuPrimitive* GetAxisSelPoint2() const;
    omuPrimitive* GetCentrifugal() const;
    omuPrimitive* GetRotaryAcceleration() const;

    static const char *TypeName(void)
        { return kloCRotationalBodyForce::constructorCmd(); }

private:
    void SetMethodsMembers();
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

class kloKRotationalBodyForceStateIntObj: public kloKScalarStateIntObj
{
public:
    kloKRotationalBodyForceStateIntObj(const kloKLoadShortcut&,
                                       const QString& stepName);

    virtual omuPrimitive* Copy() const;
    // Members
    static const char *TypeName(void)
        { return kloCRotationalBodyForceState::pythonTypeName(); }
//WYF-add
private:
    void SetStateMethodsMembers();
    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
//WYF-add end
};

#endif  // #ifdef kloKRotationalBodyForceIntObj_h
