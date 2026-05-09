#ifndef odbApiExtension_h
#define odbApiExtension_h

// Begin local includes
#include <ddrModelShortcut.h>
#include <cowBtree.h>
#include <cowBtreeCompare.h>
#include <odbEnum.h>
class odbApiExtension
{
public:
    odbApiExtension();
    virtual ~odbApiExtension();

    void SetModelShortcut(const ddrModelShortcut& sc) { shortcut = sc; }
    const ddrModelShortcut& GetModelShortcut() const { return shortcut; }

    virtual void ConstructContainer() {};

    static typTypeTag TypeId();
    virtual typTypeTag DynTypeId() const;

protected:
    ddrModelShortcut shortcut;
};

COWBTREE_DECL(odbApiTypeEnm, odbApiExtension, odbApiExtensionRepository);

COWCOW_DECL(odbApiExtensionRepository);

inline int BtreeCompare(const odbApiTypeEnm& key1, const odbApiTypeEnm& key2)
{
    return static_cast<unsigned int>(key2) - static_cast<unsigned int>(key1);
}

#endif