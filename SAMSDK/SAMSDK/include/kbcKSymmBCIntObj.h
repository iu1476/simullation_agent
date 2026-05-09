/* -*- mode: c++ -*- */
#ifndef kbcKSymmBCIntObj_h
#define kbcKSymmBCIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kbcKSymmBCIntObj.h
//
// Description:  Symm bc interface object.
//

// Includes

// Begin Local Includes

#include <kbcKBCIntObj.h>
#include <kbcCSymmBC.h>

// Forward declarations

// Class definition

class kbcKSymmBCStateIntObj: public kbcKBCStateIntObj
{
  public:

    kbcKSymmBCStateIntObj(
	const kbcKBCShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // No Methods

    // No Members

    static const char *TypeName(void)
        { return kbcCSymmBCState::pythonTypeName(); }

  private:

    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[1];
    static omuInterfaceObj::memberTable stateMembers[1];
};

class kbcKSymmBCIntObj: public kbcKBCIntObj
{
  public:

    kbcKSymmBCIntObj(const kbcKBCShortcut&);
    kbcKSymmBCIntObj(const kbcKBCShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // Methods

    omuPrimitive* SetParameters(omuArguments&);
    omuPrimitive* ModifyParameters(omuArguments&);

    // Members

    // omuPrimitive* GetFixed() const; No members

    static const char *TypeName(void)
        { return kbcCSymmBC::constructorCmd(); }
  private:

    void SetMethodsMembers();

    static omuInterfaceObj::methodTable methods[3];
    static omuInterfaceObj::memberTable members[1];
};

#endif  // #ifdef kbcKSymmBCIntObj_h
