#ifndef kamKModelFragment_h
#define kamKModelFragment_h

// Begin local includes
#include <kamCAmplitudeContainer.h>
#include <basModelFragment.h>
#include <basShortcut.h>

// Forward declarations
class basNewModel;
basMEMBER_SHORTCUT_DECL(basNewModel, kamCAmplitudeContainer, kamKAmplitudeContainerInModelShortcut);

class kamKModelFragment : public basModelFragment
{
public:

    kamKModelFragment();
    ~kamKModelFragment();
    kamKModelFragment(const kamKModelFragment&);

    omuPrimitive* ActuatorAmplitude(omuArguments& args);
    omuPrimitive* DecayAmplitude(omuArguments& args);
    omuPrimitive* EquallySpacedAmplitude(omuArguments& args);
    omuPrimitive* ModulatedAmplitude(omuArguments& args);
    omuPrimitive* PeriodicAmplitude(omuArguments& args);
    omuPrimitive* SmoothStepAmplitude(omuArguments& args);
    omuPrimitive* SolutionDependentAmplitude(omuArguments& args);
    omuPrimitive* TabularAmplitude(omuArguments& args);
    omuPrimitive* UserAmplitude(omuArguments& args);
	omuPrimitive* SpectrumAmplitude(omuArguments& args);

    omuPrimitive* GetAmplitudes();

    omuPrimitive* Copy() const;

    omuPrimitive* CopyAmplitude(omuArguments& args);
    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

};

#endif