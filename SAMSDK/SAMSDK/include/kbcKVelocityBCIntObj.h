/* -*- mode: c++ -*- */
#ifndef kbcKVelocityBCIntObj_h
#define kbcKVelocityBCIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kbcKVelocityBCIntObj.h
//
// Description:  Velocity bc interface object.
//

// Includes

// Begin Local Includes

#include <kbcKBCIntObj.h>
#include <kbcCVelocityBC.h>
// Forward declarations

// Class definitions

class kbcKVelocityBCStateIntObj: public kbcKBCStateIntObj
{
public:

    kbcKVelocityBCStateIntObj(
	const kbcKBCShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // No Methods

    // Members
    omuPrimitive* GetV1() const;
    omuPrimitive* GetV2() const;
    omuPrimitive* GetV3() const;
    omuPrimitive* GetVR1() const;
    omuPrimitive* GetVR2() const;
    omuPrimitive* GetVR3() const;
    omuPrimitive* GetV1State() const;
    omuPrimitive* GetV2State() const;
    omuPrimitive* GetV3State() const;
    omuPrimitive* GetVR1State() const;
    omuPrimitive* GetVR2State() const;
    omuPrimitive* GetVR3State() const;

    static const char *TypeName(void)
        { return kbcCVelocityBCState::pythonTypeName(); }

private:
    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

class kbcKVelocityBCIntObj: public kbcKBCIntObj
{
public:
    kbcKVelocityBCIntObj(const kbcKBCShortcut&);
    kbcKVelocityBCIntObj(
	const kbcKBCShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // Methods
    omuPrimitive* SetParameters(omuArguments&);
    omuPrimitive* ModifyParameters(omuArguments&);

    // No Members
    static const char *TypeName(void)
        { return kbcCVelocityBC::constructorCmd(); }

private:
    void SetMethodsMembers();
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kbcKVelocityBCIntObj_h
