#ifndef kbpKArbitraryProfileIntObj_h
#define kbpKArbitraryProfileIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kbpKArbitraryProfileIntObj
//

// Begin local includes
#include <kbpKProfileIntObj.h>
#include <kbpCArbitraryProfile.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kbpKArbitraryProfileIntObj : public kbpKProfileIntObj
{
public:
    kbpKArbitraryProfileIntObj(const kbpKBeamProfileShortcut& shortcut);
    virtual ~kbpKArbitraryProfileIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetTable() const;

    static const char* TypeName();
    static kbpCArbitraryProfile* ConstructObject(omuArguments& args, QString& name, bool usename = false);

protected:

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[2];
};

#endif // kbpKArbitraryProfileIntObj_h
