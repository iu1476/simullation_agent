/* -*- mode: c++ -*- */
#ifndef kbcKConnectorBCIntObj_h
#define kbcKConnectorBCIntObj_h

//
// Name: kbcKConnectorBCIntObj.h
//
// Description:  Vector bc interface object.
//

// Includes

// Begin Local Includes

#include <kbcKBCIntObj.h>
#include <kbcCConnectorBC.h>

// Forward declarations

// Class definitions
class kbcKConnectorBCStateIntObj: public kbcKBCStateIntObj
{
public:
    kbcKConnectorBCStateIntObj(const kbcKBCShortcut&, const QString& stepName);
    virtual omuPrimitive* Copy() const;

    // No Methods

    // Members
    virtual omuPrimitive* GetCorm1() const;
    virtual omuPrimitive* GetCorm2() const;
    virtual omuPrimitive* GetCorm3() const;
    virtual omuPrimitive* GetCorm4() const;
    virtual omuPrimitive* GetCorm5() const;
    virtual omuPrimitive* GetCorm6() const;
    virtual omuPrimitive* GetCorm1State() const;
    virtual omuPrimitive* GetCorm2State() const;
    virtual omuPrimitive* GetCorm3State() const;
    virtual omuPrimitive* GetCorm4State() const;
    virtual omuPrimitive* GetCorm5State() const;
    virtual omuPrimitive* GetCorm6State() const;

    static const char *TypeName(void) { return "ConnectorBCState"; }

private:
    void SetStateMethodsMembers();
    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

class kbcKConnectorBCIntObj: public kbcKBCIntObj
{
public:
    kbcKConnectorBCIntObj();
    kbcKConnectorBCIntObj(const kbcKBCShortcut&);
    virtual omuPrimitive* Copy() const;

    // Methods
    // Members
    virtual omuPrimitive* GetConnectors() const;

    // Hooks from the base class
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                   kbcCBC & bc, kbcCBCState & state, bool beingCreated,
						   bool useComplex);
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                   kbcCBC & bc, kbcCBCState & state, bool beingCreated,
		   const QString modelName);

    static const char *TypeName(void) { return "ConnectorBC"; }

private:
    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kbcKConnectorBCIntObj_h
