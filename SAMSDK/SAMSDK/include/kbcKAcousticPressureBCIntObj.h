/* -*- mode: c++ -*- */
#ifndef kbcKAcousticPressureBCIntObj_h
#define kbcKAcousticPressureBCIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kbcKAcousticPressureBCIntObj.h
//
// Description: AcousticPressure interface object.
//

// Includes

// Begin Local Includes
#include <kbcKDistributedBCIntObj.h>
#include <kbcCAcousticPressureBC.h>

// Forward declarations

// Class definition

class kbcKAcousticPressureBCStateIntObj: public kbcKDistributedBCStateIntObj
{
public:

    kbcKAcousticPressureBCStateIntObj(const kbcKBCShortcut&,
			      const QString& stepName);

    virtual omuPrimitive* Copy() const;
    // Members
    virtual omuPrimitive* GetMagnitude() const;
    virtual omuPrimitive* GetMagnitudeState() const;

    static const char *TypeName(void)
        { return kbcCAcousticPressureBCState::pythonTypeName(); }

private:
	static omuInterfaceObj::methodTable stateMethods[3];

    static omuInterfaceObj::memberTable stateMembers[3];
};

class kbcKAcousticPressureBCIntObj: public kbcKDistributedBCIntObj
{
public:
    kbcKAcousticPressureBCIntObj();
    kbcKAcousticPressureBCIntObj(const kbcKBCShortcut&);

    virtual omuPrimitive* Copy() const;

    static const char *TypeName(void)
        { return kbcCAcousticPressureBC::constructorCmd(); }

    // Hooks from the base class
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                        kbcCBC & bc, kbcCBCState & state, bool beingCreated,
						   bool useComplex);
private:
	static omuInterfaceObj::methodTable methods[3];

	static omuInterfaceObj::memberTable members[3];
};

#endif  // #ifdef kbcKAcousticPressureBCIntObj_h
