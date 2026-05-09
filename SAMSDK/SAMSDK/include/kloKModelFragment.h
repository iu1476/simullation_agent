/* -*- mode: c++ -*- */
#ifndef kloKModelFragment_h
#define kloKModelFragment_h

// Includes
// Begin Local Includes
#include <basModelFragment.h>

// Forward Declarations
class kloCLoad;
class kloCLoadState;
class kloKLoadIntObj;
class omuArguments;


// Class definition
class kloKModelFragment : public basModelFragment
{
public:

    kloKModelFragment();
    omuPrimitive* Copy() const;

    // Methods

    omuPrimitive* CopyLoad(omuArguments&);

    omuPrimitive* BodyCharge(omuArguments&);
    omuPrimitive* BodyConcentrationFlux(omuArguments&);
    omuPrimitive* BodyCurrent(omuArguments&);
    omuPrimitive* BodyForce(omuArguments&);
    omuPrimitive* BodyHeatFlux(omuArguments&);
    omuPrimitive* BoltLoad(omuArguments&);
    omuPrimitive* ConcentratedCharge(omuArguments&);
    omuPrimitive* ConcentratedConcentrationFlux(omuArguments&);
    omuPrimitive* ConcentratedCurrent(omuArguments&);
    omuPrimitive* ConcentratedForce(omuArguments&);
    omuPrimitive* ConcentratedHeatFlux(omuArguments&);
    omuPrimitive* ConcentratedPoreFluid(omuArguments&);
    omuPrimitive* ConnectorForce(omuArguments&);
    omuPrimitive* ConnectorMoment(omuArguments&);
    omuPrimitive* PEGLoad(omuArguments&);
    omuPrimitive* Gravity(omuArguments&);
    omuPrimitive* HydroFluidFlow(omuArguments&);
    omuPrimitive* InwardVolAccel(omuArguments&);
    omuPrimitive* LineLoad(omuArguments&);
    omuPrimitive* Moment(omuArguments&);
    omuPrimitive* PipePressure(omuArguments&);
    omuPrimitive* Pressure(omuArguments&);
    omuPrimitive* PressurePenetration(omuArguments&);
    omuPrimitive* ReferencePressure(omuArguments&);
    omuPrimitive* RotationalInertial(omuArguments&);
    omuPrimitive* CoriolisForce(omuArguments&);
    omuPrimitive* ShellEdgeLoad(omuArguments&);
    omuPrimitive* SurfaceTraction(omuArguments&);
    omuPrimitive* SurfaceCharge(omuArguments&);
    omuPrimitive* SurfaceConcentrationFlux(omuArguments&);
    omuPrimitive* SurfaceCurrent(omuArguments&);
    omuPrimitive* SurfaceHeatFlux(omuArguments&);
    omuPrimitive* SurfacePoreFluid(omuArguments&);
    omuPrimitive* InertiaRelief(omuArguments&);
    omuPrimitive* SubmodelStressBased(omuArguments&);
    omuPrimitive* UNEXPLoad(omuArguments&);


    void UpdateScene();

    // Members
    omuPrimitive* GetLoads() const;

    // inherited method to modify command path to trigger query
    virtual QString CommandPath(
        const QString&,
        const QString&,
        omuArguments&) const;

    void ConstructLoad(omuArguments& args,
        kloCLoad& load,
        kloCLoadState& state,
        kloKLoadIntObj& intObj, bool isGravity = false);

    void DAALoad(omuArguments& args,
        kloCLoad& load,
        kloCLoadState& state,
        kloKLoadIntObj& intObj);

private:
    static omuInterfaceObj::methodTable methods[11];
    static omuInterfaceObj::memberTable members[10];
};

#endif  // #ifdef kloK_ModelFragment_h