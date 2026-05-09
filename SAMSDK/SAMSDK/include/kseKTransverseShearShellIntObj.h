#ifndef kseKTransverseShearShellIntObj_h
#define kseKTransverseShearShellIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseKTransverseShearShellIntObj
//

// Begin local includes
#include <kseCTransverseShearShell.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations
basSHORTCUT_DECL(kseCTransverseShearShell, kseKTransverseShearShellShortcut);


class kseKTransverseShearShellIntObj : public omuInterfaceObj
{
public:
    kseKTransverseShearShellIntObj(const kseKTransverseShearShellShortcut& shortcut);
    virtual ~kseKTransverseShearShellIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetK11() const;
    omuPrimitive* GetK22() const;
    omuPrimitive* GetK12() const;

    static const char* TypeName();
    const omuShortcut& BaseShortcut() const { return shortcut; }
    const kseKTransverseShearShellShortcut& Shortcut() const { return shortcut; }
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kseCTransverseShearShell* ConstructObject(omuArguments& args);

protected:
    kseKTransverseShearShellShortcut shortcut;

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[4];
};

#endif // kseKTransverseShearShellIntObj_h