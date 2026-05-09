/* -*- mode: c++ -*- */
#ifndef kloKScalarIntObj_h
#define kloKScalarIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kloKScalarIntObj.h
//
// Description:  Scalar interface object.
//

// Includes

// Begin Local Includes
#include <kloKLoadIntObj.h>

// Forward declarations

// Class definition

class kloKScalarIntObj: public kloKLoadIntObj
{
public:

    kloKScalarIntObj();
    kloKScalarIntObj(const kloKLoadShortcut&);

    virtual omuPrimitive* Copy() const;

    // Hooks from the base class
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad & load, kloCLoadState & state,bool beingCreated);
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                 kloCLoad & baseload,kloCLoadState & basestate, bool beingCreated,
                 const QString& modName);
    omuPrimitive *GetDistributionType() const;

    static const char *TypeName(void) { return "ScalarLoad"; }

private:

    void SetMethodsMembers();
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

class kloKScalarStateIntObj: public kloKLoadStateIntObj
{
public:

    kloKScalarStateIntObj(const kloKLoadShortcut&,const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // Members
    omuPrimitive* GetMagnitude() const;
    omuPrimitive* GetMagnitudeState() const;

    static const char *TypeName(void) { return "ScalarState"; }

private:
    void SetStateMethodsMembers();
    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};


#endif  // #ifdef kloKScalarIntObj_h
