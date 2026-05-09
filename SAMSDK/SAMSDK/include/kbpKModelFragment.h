#ifndef kbpKModelFragment_h
#define kbpKModelFragment_h

// Begin local includes
#include <kbpCBeamProfileContainer.h>
#include <basModelFragment.h>
#include <basShortcut.h>

// Forward declarations
class basNewModel;
basMEMBER_SHORTCUT_DECL(basNewModel, kbpCBeamProfileContainer, kbpKBeamProfileContainerInModelShortcut);

class kbpKModelFragment : public basModelFragment
{
public:

    kbpKModelFragment();
    ~kbpKModelFragment();
    kbpKModelFragment(const kbpKModelFragment&);

    omuPrimitive* ArbitraryProfile(omuArguments& args);
    omuPrimitive* BoxProfile(omuArguments& args);
    omuPrimitive* CircularProfile(omuArguments& args);
    omuPrimitive* GeneralizedProfile(omuArguments& args);
    omuPrimitive* HexagonalProfile(omuArguments& args);
    omuPrimitive* IProfile(omuArguments& args);
    omuPrimitive* LProfile(omuArguments& args);
    omuPrimitive* PipeProfile(omuArguments& args);
    omuPrimitive* RectangularProfile(omuArguments& args);
    omuPrimitive* TProfile(omuArguments& args);
    omuPrimitive* TrapezoidalProfile(omuArguments& args);

    omuPrimitive* GetProfiles();

    omuPrimitive* Copy() const;

    omuPrimitive* CopyProfile(omuArguments& args);
    omuPrimitive* BeamProfilesFromOdb(omuArguments& args);
    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

};

#endif