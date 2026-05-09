#ifndef odaSectionIntObj_h
#define odaSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// odaSectionIntObj
//

// Begin local includes
#include <omuInterfaceObj.h>
#include <kseCSectionShortcut.h>
#include <kseCSection.h>

class odaSectionIntObj : public omuInterfaceObj
{
public:
    odaSectionIntObj(const kseCSectionShortcut& shortcut);
    virtual ~odaSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions


    // Member functions
    omuPrimitive* GetName() const;
    static const char* TypeName();
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    const kseCSectionShortcut& Shortcut() const { return shortcut; }
protected:
    kseCSectionShortcut shortcut;

private:
    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[2];
};

#endif // odaSectionIntObj_h