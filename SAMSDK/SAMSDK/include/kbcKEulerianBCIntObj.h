/* -*- mode: c++ -*- */
#ifndef kbcKEulerianBCIntObj_h
#define kbcKEulerianBCIntObj_h

// Includes


// Begin Local Includes
#include <kbcKBCIntObj.h>
#include <kbcCEulerianBC.h>


// Forward declarations


// Class definitions
class kbcKEulerianBCIntObj: public kbcKBCIntObj
{
  public:

    kbcKEulerianBCIntObj();
    kbcKEulerianBCIntObj(const kbcKBCShortcut&);

    virtual omuPrimitive* Copy() const;
    virtual void ReadRegion(omuArguments& args,
	    const QString& modelName, kbcCBC& bc);

    // Hook Methods
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
	    kbcCBC &bc,kbcCBCState &state,bool beingCreated,bool useComplex);

    // Methods
    omuPrimitive* SetParameters(omuArguments&);
    omuPrimitive* ModifyParameters(omuArguments&);

    // No Members

    static const char *TypeName(void) { return "EulerianBC"; }

  private:

    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};


// Class definitions
class kbcKEulerianBCStateIntObj: public kbcKBCStateIntObj
{
  public:

    kbcKEulerianBCStateIntObj(
	    const kbcKBCShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // No Methods

    // Members
    omuPrimitive* GetDefinition() const;
    omuPrimitive* GetDefinitionState() const;
    omuPrimitive* GetInflowType() const;
    omuPrimitive* GetInflowTypeState() const;
    omuPrimitive* GetOutflowType() const;
    omuPrimitive* GetOutflowTypeState() const;

    static const char *TypeName(void) { return "EulerianBCState"; }

  private:

    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

#endif
