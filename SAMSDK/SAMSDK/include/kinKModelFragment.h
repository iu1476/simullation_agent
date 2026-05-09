#ifndef kinKModelFragment_h
#define kinKModelFragment_h

//
// File Name: kinKModelFragment.h
//
// Description:  Describe the python command language interface to the
//               interaction module functionality.
//

// Includes

// Begin Local Includes

#include <basModelFragment.h>
#include <basNewModel.h>
#include <kinCContactControlContainer.h>
#include <kinCContactInitContainer.h>

// Forward Declarations

class rgnCRegionRef;

// Shortcut

basMEMBER_SHORTCUT_DECL(basNewModel, kinCContactControlContainer, kinKContCtrlContainerInModelShortcut);
basMEMBER_SHORTCUT_DECL(basNewModel, kinCContactInitContainer, kinKContInitContainerInModelShortcut);



// Class definition

class kinKModelFragment: public basModelFragment
{
  public:

    kinKModelFragment();
   ~kinKModelFragment();
    omuPrimitive *Copy() const;

    // Methods

    omuPrimitive* CopyInteraction(omuArguments&);
    omuPrimitive* AcousticImpedance(omuArguments&);
    omuPrimitive* ActuatorSensor(omuArguments&);
    omuPrimitive* AutoContact(omuArguments&);
    omuPrimitive* CavityRadiation(omuArguments&);
    omuPrimitive* ConcFilmCondition(omuArguments&);
    omuPrimitive* ConcRadiationToAmbient(omuArguments&);
    omuPrimitive* ContactExp(omuArguments&);
    omuPrimitive* ContactStd(omuArguments&);
    omuPrimitive* CyclicSymmetry(omuArguments&);
    omuPrimitive* ElasticFoundation(omuArguments&);
    omuPrimitive* FilmCondition(omuArguments&);
    omuPrimitive* FSICosimulation(omuArguments&);
    omuPrimitive* IncidentWave(omuArguments&);
    omuPrimitive* ModelChange(omuArguments&);
	omuPrimitive* PressurePenetration(omuArguments&);
    omuPrimitive* RadiationToAmbient(omuArguments&);
    omuPrimitive* SelfContactStd(omuArguments&);
    omuPrimitive* SelfContactXpl(omuArguments&);
    omuPrimitive* StdXplCosimulation(omuArguments&);
    omuPrimitive* SurfaceToSurfaceContactStd(omuArguments&);
    omuPrimitive* SurfaceToSurfaceContactXpl(omuArguments&);
    omuPrimitive* UnjournaledSurfaceToSurfaceContactStd(omuArguments&);
    omuPrimitive* UnjournaledSurfaceToSurfaceContactXpl(omuArguments&);
    omuPrimitive* XFEMCrackGrowth(omuArguments&);

    omuPrimitive* CopyInteractionProperty(omuArguments&);
    omuPrimitive* AcousticImpedanceProp(omuArguments&);
	//add
	omuPrimitive* MFluid(omuArguments&);
	omuPrimitive* MFluidProp(omuArguments&);

    omuPrimitive* ActuatorSensorProp(omuArguments&);
    omuPrimitive* CavityRadiationProp(omuArguments&);
    omuPrimitive* ContactProperty(omuArguments&);
    omuPrimitive* FilmConditionProp(omuArguments&);
    omuPrimitive* IncidentWaveProperty(omuArguments&);

    omuPrimitive* CopyContactControl(omuArguments &args);
    omuPrimitive* ExpContactControl(omuArguments &args);
    omuPrimitive* StdContactControl(omuArguments &args);

    omuPrimitive* CopyContactInit(omuArguments &args);
    omuPrimitive* StdInitialization(omuArguments &args);

    // Members

	omuPrimitive* GetInteractions() const;

    omuPrimitive* GetInteractionProperties() const;
    omuPrimitive* GetContactControls() const;
    omuPrimitive* GetContactInitializations() const;

    // inheritted method to modify command path to trigger query
    virtual QString CommandPath(
	const QString &,
	const QString &,
	omuArguments &) const;

  private:

//     void CheckInteraction(typTypeTag interactionType,
// 			const QString& createStepName);

    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

#endif  // #ifdef kinKModelFragment_h
