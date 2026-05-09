#ifndef kbpKCircularProfileIntObj_h
#define kbpKCircularProfileIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kbpKCircularProfileIntObj
//

// Begin local includes
#include <kbpKProfileIntObj.h>
#include <kbpCCircularProfile.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kbpKCircularProfileIntObj : public kbpKProfileIntObj
{
public:
    kbpKCircularProfileIntObj( const kbpKBeamProfileShortcut& shortcut );
    virtual ~kbpKCircularProfileIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

	omuPrimitive* SetValues(omuArguments&);

    // Member functions
	omuPrimitive* GetR() const;

    static const char* TypeName();
    static kbpCCircularProfile* ConstructObject( omuArguments& args, QString& name, bool usename = false );

protected:

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[2];
};

#endif // kbpKCircularProfileIntObj_h
