/* -*- mode: c++ -*- */
#ifndef kbcKTypeBCIntObj_h
#define kbcKTypeBCIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kbcKTypeBCIntObj.h
//
// Description:  Type bc interface object.
//

// Includes

// Begin Local Includes

#include <kbcKBCIntObj.h>
#include <kbcCTypeBC.h>

// Forward declarations

// Class definitions
class kbcKTypeBCStateIntObj: public kbcKBCStateIntObj
{
  public:

    kbcKTypeBCStateIntObj(
	const kbcKBCShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // No Methods

    // Members
    omuPrimitive* GetBuckleCase() const;
    omuPrimitive* GetTypeName() const;
    omuPrimitive* GetTypeNameState() const;

    static const char *TypeName(void) { return "TypeBCState"; }

  private:

    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[2];
    static omuInterfaceObj::memberTable stateMembers[1];
};

class kbcKTypeBCIntObj: public kbcKBCIntObj
{
  public:

    kbcKTypeBCIntObj(const kbcKBCShortcut&);

    virtual omuPrimitive* Copy() const;

    // Methods

    omuPrimitive* SetParameters(omuArguments&);
    omuPrimitive* ModifyParameters(omuArguments&);

    // Members
    static void ReadTypeBCName(
	omuArguments&, kbcCPropTypeBCName&, const char*);

    static const char *TypeName(void) { return "TypeBC"; }
  private:

    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[3];
    static omuInterfaceObj::memberTable members[1];
};

#endif  // #ifdef kbcKTypeBCIntObj_h



