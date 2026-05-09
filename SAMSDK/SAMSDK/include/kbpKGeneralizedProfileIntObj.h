#ifndef kbpKGeneralizedProfileIntObj_h
#define kbpKGeneralizedProfileIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kbpKGeneralizedProfileIntObj
//

// Begin local includes
#include <kbpKProfileIntObj.h>
#include <kbpCGeneralizedProfile.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kbpKGeneralizedProfileIntObj : public kbpKProfileIntObj
{
public:
    kbpKGeneralizedProfileIntObj(const kbpKBeamProfileShortcut& shortcut);
    virtual ~kbpKGeneralizedProfileIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetArea() const;
    omuPrimitive* GetI11() const;
    omuPrimitive* GetI12() const;
    omuPrimitive* GetI22() const;
    omuPrimitive* GetJ() const;
    omuPrimitive* GetGammaO() const;
    omuPrimitive* GetGammaW() const;

    static const char* TypeName();
    static kbpCGeneralizedProfile* ConstructObject(omuArguments& args, QString& name, bool usename = false);

protected:

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[8];
};

#endif // kbpKGeneralizedProfileIntObj_h