// -*- mode: c++ -*-
#ifndef uddAnnotationShortcut_h
#define uddAnnotationShortcut_h

// Begin local includes
#include <ddrShortcut.h>
#include <uddUserData.h>
#include <annCAnnotation.h>
#include <annCAnnotationContainer.h>

ddrSHORTCUT_DECL(annCAnnotation, uddAnnotationOdbShortcut);
ddrSHORTCUT_DECL(annCAnnotationContainer, uddAnnotationContainerOdbShortcut);
ddrMEMBER_SHORTCUT_DECL(uddUserData, annCAnnotationContainer, uddAnnotationContainerInUserDataShortcut);


// Member shortcut for a dictionary where objects can be referenced by ids.

class uddAnnotationInAnnotationContainerOdbShortcut : public ddrShortcutImpl<annCAnnotation>
{
public:

    uddAnnotationInAnnotationContainerOdbShortcut(
        const uddAnnotationContainerOdbShortcut& p,
        unsigned id
    ) : m_parent(p), m_id(id), m_ClsUid(clsUid::AllocateUid())
    {}

    virtual omuShortcutImpl* Copy() const;

    virtual const annCAnnotation& ConstGet(const ddrDdbContainer& ddbCont) const;
    virtual annCAnnotation& Get(ddrDdbContainer& ddbCont) const;

    annCAnnotationContainer& GetParent(ddrDdbContainer& ddbCont) const {
        return m_parent.Get(ddbCont);
    }
    const annCAnnotationContainer& ConstGetParent(const ddrDdbContainer& ddbCont) const {
        return m_parent.ConstGet(ddbCont);
    }

    virtual QString Name() const;
    virtual QString Path() const;
    virtual QString DdbName() const;

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    uddAnnotationInAnnotationContainerOdbShortcut(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    int m_id;
    ddrShortcut<annCAnnotationContainer> m_parent;

    clsUid m_ClsUid;
};

#endif