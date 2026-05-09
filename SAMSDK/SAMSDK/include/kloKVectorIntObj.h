/* -*- mode: c++ -*- */
#ifndef kloKVectorIntObj_h
#define kloKVectorIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kloKVectorIntObj.h
//
// Description:  Vector interface object.
//

// Includes

// Begin Local Includes
#include <kloKLoadIntObj.h>

// Forward declarations

// Class definition

class kloKVectorIntObj: public kloKLoadIntObj
{
public:

    kloKVectorIntObj(bool setMembers = true);
    kloKVectorIntObj(const kloKLoadShortcut&, bool setMembers = true);

    virtual omuPrimitive* Copy() const;

    // Hooks from the base class
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad & load, kloCLoadState & state,bool beingCreated);
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                 kloCLoad & baseload,kloCLoadState & basestate, bool beingCreated,
                 const QString& modName);
    omuPrimitive *GetDistributionType() const;

    // No Members
    static const char *TypeName(void) { return "Vector"; }

protected:

    virtual void SetVectorMethodsMembers();

    static omuInterfaceObj::methodTable vectorMethods[];
    static omuInterfaceObj::memberTable vectorMembers[];
};

class kloKVectorStateIntObj: public kloKLoadStateIntObj
{
public:

    kloKVectorStateIntObj(const kloKLoadShortcut&,const QString& stepName,
		      bool setMembers = true);

    virtual omuPrimitive* Copy() const;

    // Members
    omuPrimitive* GetC1() const;
    omuPrimitive* GetC2() const;
    omuPrimitive* GetC3() const;
    omuPrimitive* GetC1State() const;
    omuPrimitive* GetC2State() const;
    omuPrimitive* GetC3State() const;

    static const char *TypeName(void) { return "VectorState"; }

protected:
    virtual void SetVectorStateMethodsMembers();

    static omuInterfaceObj::methodTable vectorStateMethods[];
    static omuInterfaceObj::memberTable vectorStateMembers[];
};

#endif  // #ifdef kloK_VectorIntObj_h
