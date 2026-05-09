#ifndef kbpKProfileIntObj_h
#define kbpKProfileIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kbpKProfileIntObj
//

// Begin local includes
#include <kbpCBeamProfile.h>
#include <omuMemberIntObj.h>
#include <basShortcut.h>

// Shortcut declarations
basSHORTCUT_DECL(kbpCBeamProfile, kbpKBeamProfileShortcut);


class kbpKProfileIntObj : public omuMemberIntObj
{
public:
    kbpKProfileIntObj(const kbpKBeamProfileShortcut& shortcut);
    virtual ~kbpKProfileIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions
    // 
    // Member functions

    static const char* TypeName();
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    const kbpKBeamProfileShortcut& Shortcut() const { return shortcut; }
    virtual QString Repr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

protected:
    kbpKBeamProfileShortcut shortcut;

private:
    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[1];
};

#endif // kbpKProfileIntObj_h