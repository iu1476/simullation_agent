#ifndef kmaAOdbFragment_h
#define kmaAOdbFragment_h

// Begin local includes
#include <kmaCMaterialContainer.h>
#include <odaOdbFragment.h>

class kmaAOdbFragment : public odaOdbFragment
{
public:
    kmaAOdbFragment();
    ~kmaAOdbFragment();
    kmaAOdbFragment(const kmaAOdbFragment&);

    omuPrimitive* Material(omuArguments& args);

    omuPrimitive* GetMaterials();

    omuPrimitive* Copy() const;

    virtual QString CommandPath(const QString&, const QString&, omuArguments&) const;

};

#endif