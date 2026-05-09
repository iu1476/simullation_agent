/* -*- mode: c++ -*- */
#ifndef kbcKAcousticNormalVibrationVelocityBCIntObj_h
#define kbcKAcousticNormalVibrationVelocityBCIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kbcKAcousticNormalVibrationVelocityBCIntObj.h
//
// Description: AcousticPressure interface object.
//

// Includes

// Begin Local Includes
#include <kbcKDistributedBCIntObj.h>
#include <kbcCAcousticNormalVibrationVelocityBC.h>

// Forward declarations

// Class definition

class kbcKAcousticNormalVibrationVelocityBCStateIntObj: public kbcKBCStateIntObj
{
public:

    kbcKAcousticNormalVibrationVelocityBCStateIntObj(const kbcKBCShortcut&,
			      const QString& stepName);

    virtual omuPrimitive* Copy() const;
    // Members
    virtual omuPrimitive* GetMagnitude() const;
    virtual omuPrimitive* GetMagnitudeState() const;

    static const char *TypeName(void)
        { return kbcCAcousticNormalVibrationVelocityBCState::pythonTypeName(); }

private:
	static omuInterfaceObj::methodTable stateMethods[3];

    static omuInterfaceObj::memberTable stateMembers[3];
};

class kbcKAcousticNormalVibrationVelocityBCIntObj: public kbcKBCIntObj
{
public:
    kbcKAcousticNormalVibrationVelocityBCIntObj();
    kbcKAcousticNormalVibrationVelocityBCIntObj(const kbcKBCShortcut&);

    virtual omuPrimitive* Copy() const;

    static const char *TypeName(void)
        { return kbcCAcousticNormalVibrationVelocityBC::constructorCmd(); }

    // Hooks from the base class
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                        kbcCBC & bc, kbcCBCState & state, bool beingCreated,
						   bool useComplex);
private:
	static omuInterfaceObj::methodTable methods[3];

	static omuInterfaceObj::memberTable members[3];
};

#endif  // #ifdef kbcKAcousticNormalVibrationVelocityBCIntObj_h
