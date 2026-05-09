#ifndef kseATransverseShearBeamIntObj_h
#define kseATransverseShearBeamIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseATransverseShearBeamIntObj
//

// Begin local includes
#include <omuInterfaceObj.h>
#include <kseCTransShearBeamShortcut.h>
#include <kseCTransverseShearBeam.h>

class kseATransverseShearBeamIntObj : public omuInterfaceObj
{
public:
    kseATransverseShearBeamIntObj(const kseCTransverseShearBeamShortcut& shortcut);
    virtual ~kseATransverseShearBeamIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetK23() const;
    omuPrimitive* GetK13() const;
    omuPrimitive* GetSlendernessCompensation() const;

    static const char* TypeName();
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    const kseCTransverseShearBeamShortcut& Shortcut() const { return shortcut; }
    static kseCTransverseShearBeam* ConstructObject(omuArguments& args);

protected:
    kseCTransverseShearBeamShortcut shortcut;

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[4];
};

#endif // kseATransverseShearBeamIntObj_h