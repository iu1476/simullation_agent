#ifndef kseAOdbFragment_h
#define kseAOdbFragment_h

// Begin local includes
#include <kseCSectionContainer.h>
#include <odaOdbFragment.h>

class kseAOdbFragment : public odaOdbFragment
{
public:
    kseAOdbFragment();
    ~kseAOdbFragment();
    kseAOdbFragment(const kseAOdbFragment&);

    omuPrimitive* AcousticInfiniteSection(omuArguments& args);
    omuPrimitive* AcousticInterfaceSection(omuArguments& args);
    omuPrimitive* BeamSection(omuArguments& args);
    omuPrimitive* CohesiveSection(omuArguments& args);
    omuPrimitive* CompositeShellSection(omuArguments& args);
    omuPrimitive* CompositeSolidSection(omuArguments& args);
    omuPrimitive* ConnectorSection(omuArguments& args);
    omuPrimitive* GasketSection(omuArguments& args);
    omuPrimitive* GeneralStiffnessSection(omuArguments& args);
    omuPrimitive* GeometryShellSection(omuArguments& args);
    omuPrimitive* HomogeneousFluidSection(omuArguments& args);
    omuPrimitive* HomogeneousShellSection(omuArguments& args);
    omuPrimitive* HomogeneousSolidSection(omuArguments& args);
    omuPrimitive* MembraneSection(omuArguments& args);
    omuPrimitive* PEGSection(omuArguments& args);
    omuPrimitive* SurfaceSection(omuArguments& args);
    omuPrimitive* TrussSection(omuArguments& args);

    omuPrimitive* GetSections();

    omuPrimitive* Copy() const;

    omuPrimitive* CopySection(omuArguments& args);

    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

};

#endif