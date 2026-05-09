#ifndef kbpKIProfileIntObj_h
#define kbpKIProfileIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kbpKIProfileIntObj
//

// Begin local includes
#include <kbpKProfileIntObj.h>
#include <kbpCIbeamProfile.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kbpKIProfileIntObj : public kbpKProfileIntObj
{
public:
    kbpKIProfileIntObj(const kbpKBeamProfileShortcut& shortcut);
    virtual ~kbpKIProfileIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetL() const;
    omuPrimitive* GetH() const;
    omuPrimitive* GetB1() const;
    omuPrimitive* GetB2() const;
    omuPrimitive* GetT1() const;
    omuPrimitive* GetT2() const;
    omuPrimitive* GetT3() const;

    static const char* TypeName();
    static kbpCIbeamProfile* ConstructObject(omuArguments& args, QString& name, bool usename = false);

protected:

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[8];
};

#endif // kbpKIProfileIntObj_h