#ifndef kseATrussSectionIntObj_h
#define kseATrussSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseA_TrussSectionIntObj
//

// Begin local includes
#include <odaSectionIntObj.h>
#include <kseCTrussSection.h>

class kseATrussSectionIntObj : public odaSectionIntObj
{
public:
    kseATrussSectionIntObj(const kseCSectionShortcut& shortcut);
    virtual ~kseATrussSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetArea() const;
    omuPrimitive* GetMaterial() const;

    static const char* TypeName();
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    static kseCTrussSection* ConstructObject(omuArguments& args, QString& name, bool usename = false);


private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[3];
};

#endif // kseATrussSectionIntObj_h