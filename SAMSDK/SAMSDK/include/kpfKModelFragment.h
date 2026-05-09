/* -*- mode: c++ -*- */
#ifndef kpfKModelFragment_h
#define kpfKModelFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kpfKModelFragment.h
//
// Description:  Describe the python command language interface to the
//               load module functionality.
//

// Includes

// Begin Local Includes

#include <basModelFragment.h>



// Forward Declarations

class kpfCField;
class kpfCFieldState;
class kpfKFieldIntObj;
class omuArguments;


// Class definition

class kpfKModelFragment : public basModelFragment
{
public:
    kpfKModelFragment();
    omuPrimitive *Copy() const;

    // Methods
    omuPrimitive* CopyField(omuArguments&);
    omuPrimitive* Temperature(omuArguments&);
    omuPrimitive* PressureStress(omuArguments&);
    omuPrimitive* MassFlowRate(omuArguments&);
    omuPrimitive* GeneralField(omuArguments&);
    omuPrimitive* Velocity(omuArguments&);
    omuPrimitive* MaterialAssignment(omuArguments&);
    omuPrimitive* Stress(omuArguments&);
    omuPrimitive* VoidsRatio(omuArguments&);
    omuPrimitive* RelativeDensity(omuArguments&);
    omuPrimitive* Saturation(omuArguments&);
    omuPrimitive* Concentration(omuArguments&);
    omuPrimitive* Hardening(omuArguments&);
    omuPrimitive* PorePressure(omuArguments&);
    omuPrimitive* SDV(omuArguments&);
    omuPrimitive* InitialState(omuArguments&);
    omuPrimitive* FluidThermalEnergy(omuArguments&);
    omuPrimitive* FluidTurbulence(omuArguments&);
    omuPrimitive* FluidVelocity(omuArguments&);
    omuPrimitive* FluidDensity(omuArguments&);

    omuPrimitive* TemperatureIC(omuArguments&);
    omuPrimitive* TransVelocityIC(omuArguments&);
    omuPrimitive* CopyIC(omuArguments&);

    void UpdateScene();

    // Members
    omuPrimitive* GetFields() const;

    // inherited method to modify command path to trigger query
    virtual QString CommandPath(
	const QString &,
	const QString &,
	omuArguments &) const;

    void ConstructField(omuArguments &args, kpfCField &load,
            kpfCFieldState &state, kpfKFieldIntObj &intObj,
            QString createStepName="");
private:
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kpfKModelFragment_h
