#ifndef kseASolidSectionIntObj_h
#define kseASolidSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseASolidSectionIntObj
//

// Begin local includes
#include <odaSectionIntObj.h>
#include <kseCSolidSection.h>

class kseASolidSectionIntObj: public odaSectionIntObj
{
  public:
    kseASolidSectionIntObj(const kseCSectionShortcut& shortcut);
    virtual ~kseASolidSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions


    // Member functions

    static const char* TypeName();
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }

  private:
    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[1];
};

#endif // kseASolidSectionIntObj_h
