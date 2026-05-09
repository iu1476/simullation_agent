#ifndef kbpKTProfileIntObj_h
#define kbpKTProfileIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kbpKTProfileIntObj
//

// Begin local includes
#include <kbpKProfileIntObj.h>
#include <kbpCTbeamProfile.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kbpKTProfileIntObj : public kbpKProfileIntObj
{
public:
    kbpKTProfileIntObj(const kbpKBeamProfileShortcut& shortcut);
    virtual ~kbpKTProfileIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetB() const;
    omuPrimitive* GetH() const;
    omuPrimitive* GetL() const;
    omuPrimitive* GetTf() const;
    omuPrimitive* GetTw() const;

    static const char* TypeName();
    static kbpCTbeamProfile* ConstructObject(omuArguments& args, QString& name, bool usename = false);

protected:

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[6];
};

#endif // kbpKTProfileIntObj_h