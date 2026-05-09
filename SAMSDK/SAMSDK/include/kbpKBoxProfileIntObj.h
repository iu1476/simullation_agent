#ifndef kbpKBoxProfileIntObj_h
#define kbpKBoxProfileIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kbpKBoxProfileIntObj
//

// Begin local includes
#include <kbpKProfileIntObj.h>
#include <kbpCBoxProfile.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kbpKBoxProfileIntObj : public kbpKProfileIntObj
{
public:
    kbpKBoxProfileIntObj( const kbpKBeamProfileShortcut& shortcut );
    virtual ~kbpKBoxProfileIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetA() const;
    omuPrimitive* GetB() const;
    omuPrimitive* GetUniformThickness() const;
    omuPrimitive* GetT1() const;
    omuPrimitive* GetT2() const;
    omuPrimitive* GetT3() const;
    omuPrimitive* GetT4() const;

    static const char* TypeName();
    static kbpCBoxProfile* ConstructObject( omuArguments& args, QString& name, bool usename = false );

protected:

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[8];
};

#endif // kbpKBoxProfileIntObj_h
