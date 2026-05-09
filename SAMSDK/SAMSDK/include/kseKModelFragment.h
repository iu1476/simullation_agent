#ifndef kseKModelFragment_h
#define kseKModelFragment_h

// Begin local includes
#include <kseCSectionContainer.h>
#include <basModelFragment.h>
#include <basShortcut.h>

// Forward declarations
class basNewModel;
basMEMBER_SHORTCUT_DECL(basNewModel, kseCSectionContainer, kseKSectionContainerInModelShortcut);

class kseKModelFragment : public basModelFragment
{
public:

    kseKModelFragment();
    ~kseKModelFragment();
    kseKModelFragment(const kseKModelFragment&);

    omuPrimitive* AcousticInfiniteSection(omuArguments& args);
    omuPrimitive* AcousticInterfaceSection(omuArguments& args);
    omuPrimitive* BeamSection(omuArguments& args);
    omuPrimitive* CohesiveSection(omuArguments& args);
    omuPrimitive* CompositeShellSection(omuArguments& args);
    omuPrimitive* CompositeSolidSection(omuArguments& args);
    omuPrimitive* ConnectorSection(omuArguments& args);
    omuPrimitive* EulerianSection(omuArguments& args);
    omuPrimitive* GasketSection(omuArguments& args);
    omuPrimitive* GeneralStiffnessSection(omuArguments& args);
    omuPrimitive* HomogeneousFluidSection(omuArguments& args);
    omuPrimitive* HomogeneousShellSection(omuArguments& args);
    omuPrimitive* HomogeneousSolidSection(omuArguments& args);
    omuPrimitive* MembraneSection(omuArguments& args);
    omuPrimitive* MPCSection(omuArguments& args);
    omuPrimitive* PEGSection(omuArguments& args);
    omuPrimitive* PointSection(omuArguments& args);
    omuPrimitive* SurfaceSection(omuArguments& args);
    omuPrimitive* TrussSection(omuArguments& args);
	omuPrimitive* AcousticBemSection(omuArguments& args);

    omuPrimitive* GetSections();

    omuPrimitive* Copy() const;

    omuPrimitive* CopySection(omuArguments& args);
    omuPrimitive* SectionsFromOdb(omuArguments& args);
    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

private:
    void UpdateDisplay() const;

};

#endif