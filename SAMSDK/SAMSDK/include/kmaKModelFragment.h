#ifndef kmaKModelFragment_h
#define kmaKModelFragment_h

// Begin local includes
#include <kmaCMaterialContainer.h>
#include <basModelFragment.h>
#include <basShortcut.h>

// Forward declarations
class basNewModel;
basMEMBER_SHORTCUT_DECL(basNewModel, kmaCMaterialContainer, kmaKMaterialContainerInModelShortcut);

class kmaKModelFragment : public basModelFragment
{
public:

    kmaKModelFragment();
    ~kmaKModelFragment();
    kmaKModelFragment( const kmaKModelFragment& copy);

    omuPrimitive* Material(omuArguments& args);

    omuPrimitive* GetMaterials();

    omuPrimitive* Copy() const;

    omuPrimitive* MaterialsFromOdb( omuArguments& args );
    virtual QString CommandPath( const QString&, const QString&, omuArguments&) const;
};

#endif
