/* -*- mode: c++ -*- */
#ifndef kbcKConnDisplacementBCIntObj_h
#define kbcKConnDisplacementBCIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kbcKConnDisplacementBCIntObj.h
//
// Description:  Displacement bc interface object.
//

// Includes

// Begin Local Includes

#include <kbcKConnectorBCIntObj.h>
#include <kbcCConnDisplacementBC.h>

// Forward declarations

// Class definitions

class kbcKConnDisplacementBCStateIntObj: public kbcKConnectorBCStateIntObj
{
public:
    kbcKConnDisplacementBCStateIntObj(const kbcKBCShortcut&, const QString& stepName);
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
    omuPrimitive* GetBuckleCase() const;

    static const char *TypeName(void)
        { return kbcCConnDisplacementBCState::pythonTypeName(); }

private:
    void SetStateMethodsMembers();
    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

class kbcKConnDisplacementBCIntObj: public kbcKConnectorBCIntObj
{
public:
    kbcKConnDisplacementBCIntObj();
    kbcKConnDisplacementBCIntObj(const kbcKBCShortcut&);
    virtual omuPrimitive* Copy() const;

    // Methods
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                     kbcCBC &bc, kbcCBCState &state, bool beingCreated, 
						   bool useComplex);
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                     kbcCBC & bc, kbcCBCState & state, bool beingCreated,
		     const QString modelName);

    // Members
    omuPrimitive* GetFixed() const;

    static const char *TypeName(void)
        { return kbcCConnDisplacementBC::constructorCmd(); }

private:
    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kbcKConnDisplacementBCIntObj_h
