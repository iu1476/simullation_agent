#ifndef kseKTransverseShearBeamIntObj_h
#define kseKTransverseShearBeamIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseKTransverseShearBeamIntObj
//

// Begin local includes
#include <kseCTransverseShearBeam.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations
basSHORTCUT_DECL(kseCTransverseShearBeam, kseKTransverseShearBeamShortcut);


class kseKTransverseShearBeamIntObj: public omuInterfaceObj
{
  public:
    kseKTransverseShearBeamIntObj(const kseKTransverseShearBeamShortcut& shortcut);
    virtual ~kseKTransverseShearBeamIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetK23() const;
    omuPrimitive* GetK13() const;
    omuPrimitive* GetSlendernessCompensation() const;
    omuPrimitive* GetSCFDefinition() const;

    static const char* TypeName();
    const omuShortcut& BaseShortcut() const { return shortcut; }
    const kseKTransverseShearBeamShortcut& Shortcut() const { return shortcut; }
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kseCTransverseShearBeam* ConstructObject(omuArguments& args);

  protected:
    kseKTransverseShearBeamShortcut shortcut;

  private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[5];
};

#endif // kseKTransverseShearBeamIntObj_h
