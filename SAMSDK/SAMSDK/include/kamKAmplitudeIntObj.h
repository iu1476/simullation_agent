#ifndef kamKAmplitudeIntObj_h
#define kamKAmplitudeIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kamKAmplitudeIntObj
//

// Begin local includes
#include <kamCAmplitude.h>
#include <omuMemberIntObj.h>
#include <basShortcut.h>

// Shortcut declarations
basSHORTCUT_DECL(kamCAmplitude, kamKAmplitudeShortcut);


class kamKAmplitudeIntObj : public omuMemberIntObj
{
public:
    kamKAmplitudeIntObj(const kamKAmplitudeShortcut& shortcut);
    virtual ~kamKAmplitudeIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    // Member functions
    omuPrimitive* GetTimeSpan() const;

    static const char* TypeName();
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    const kamKAmplitudeShortcut& Shortcut() const { return shortcut; }
    virtual QString Repr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

protected:
    kamKAmplitudeShortcut shortcut;

private:
    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[2];
};

#endif // kamKAmplitudeIntObj_h