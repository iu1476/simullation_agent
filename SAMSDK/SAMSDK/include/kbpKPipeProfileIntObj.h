#ifndef kbpKPipeProfileIntObj_h
#define kbpKPipeProfileIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kbpKPipeProfileIntObj
//

// Begin local includes
#include <kbpKProfileIntObj.h>
#include <kbpCPipeProfile.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kbpKPipeProfileIntObj : public kbpKProfileIntObj
{
public:
    kbpKPipeProfileIntObj(const kbpKBeamProfileShortcut& shortcut);
    virtual ~kbpKPipeProfileIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetR() const;
    omuPrimitive* GetT() const;

    static const char* TypeName();
    static kbpCPipeProfile* ConstructObject(omuArguments& args, QString& name, bool usename = false);

protected:

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[3];
};

#endif // kbpKPipeProfileIntObj_h