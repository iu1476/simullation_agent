#ifndef kseKSectionIntObj_h
#define kseKSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseKSectionIntObj
//

// Begin local includes
#include <kseCSection.h>
#include <omuMemberIntObj.h>
#include <basShortcut.h>

// Shortcut declarations
basSHORTCUT_DECL(kseCSection, kseKSectionShortcut);


class kseKSectionIntObj : public omuMemberIntObj
{
public:
    kseKSectionIntObj(const kseKSectionShortcut& shortcut);
    virtual ~kseKSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions


    // Member functions

    static const char* TypeName();
    const omuShortcut& BaseShortcut() const { return shortcut; }
    const kseKSectionShortcut& Shortcut() const { return shortcut; }
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    virtual QString Repr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const { return 0; }

protected:
    kseKSectionShortcut shortcut;

private:
    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[1];
};

#endif // kseKSectionIntObj_h