#ifndef kseAShellSectionIntObj_h
#define kseAShellSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseAShellSectionIntObj
//

// Begin local includes
#include <odaSectionIntObj.h>
#include <kseCShellSection.h>

class kseAShellSectionIntObj: public odaSectionIntObj
{
  public:
    kseAShellSectionIntObj(const kseCSectionShortcut& shortcut);
    virtual ~kseAShellSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* TransverseShear(omuArguments&);

    // Member functions
    omuPrimitive* GetTransverseShear() const;

    static const char* TypeName();
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }

  private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[2];
};

#endif // kseAShellSectionIntObj_h
