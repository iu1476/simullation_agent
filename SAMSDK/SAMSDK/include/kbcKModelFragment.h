/* -*- mode: c++ -*- */
#ifndef kbcKModelFragment_h
#define kbcKModelFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kbcKModelFragment.h
//
// Description:  Describe the python command language interface to the
//               bc module functionality.
//

// Includes

// Begin Local Includes
#include <basModelFragment.h>
#include <kbcCBC.h>
#include <kbcKBCIntObj.h>

// Forward Declarations
class kbcCTypeBCState;

// Class definition
class kbcKModelFragment : public basModelFragment
{
public:
    kbcKModelFragment();
   ~kbcKModelFragment();
    omuPrimitive *Copy() const;

    // Methods
    omuPrimitive* CopyBC(omuArguments&);
    omuPrimitive* AccelerationBC(omuArguments&);
    omuPrimitive* DisplacementBC(omuArguments&);
    omuPrimitive* EncastreBC(omuArguments&);
    omuPrimitive* PinnedBC(omuArguments&);
    omuPrimitive* SymmBC(omuArguments&);
    omuPrimitive* TemperatureBC(omuArguments&);
    omuPrimitive* VelocityBC(omuArguments&);
    omuPrimitive* XasymmBC(omuArguments&);
    omuPrimitive* XsymmBC(omuArguments&);
    omuPrimitive* YasymmBC(omuArguments&);
    omuPrimitive* YsymmBC(omuArguments&);
    omuPrimitive* ZasymmBC(omuArguments&);
    omuPrimitive* ZsymmBC(omuArguments&);
    omuPrimitive* PorePressureBC(omuArguments&);
    omuPrimitive* AcousticPressureBC(omuArguments&);
    omuPrimitive* ConcentrationBC(omuArguments&);
    omuPrimitive* ElectricPotentialBC(omuArguments&);
    omuPrimitive* FluidCavityPressureBC(omuArguments&);
    omuPrimitive* SubmodelBC(omuArguments&);
    omuPrimitive* ConnDisplacementBC(omuArguments&);
    omuPrimitive* ConnVelocityBC(omuArguments&);
    omuPrimitive* ConnAccelerationBC(omuArguments&);
    omuPrimitive* MaterialFlowBC(omuArguments&);
    omuPrimitive* EulerianBC(omuArguments&);
    omuPrimitive* EulerianMotionBC(omuArguments&);
    omuPrimitive* FluidInletOutletBC(omuArguments&);
    omuPrimitive* FluidWallConditionBC(omuArguments&);
	omuPrimitive* AcousticNormalVibrationVelocityBC(omuArguments&);


    // Members
    omuPrimitive* GetBCs() const;

    // inherited method to modify command path to trigger query
    virtual QString CommandPath(
                    const QString &,
		    const QString &,
		    omuArguments &) const;

    void ConstructBC(omuArguments &args,
		       kbcCBC &bc,
		       kbcCBCState &state,
		       kbcKBCIntObj &intObj);

private:
    omuPrimitive* ReadTypeBC(omuArguments&, kbcCTypeBCState&);
    static omuInterfaceObj::methodTable methods[20];
    static omuInterfaceObj::memberTable members[10];
};

#endif  // #ifdef kbcKModelFragment_h
