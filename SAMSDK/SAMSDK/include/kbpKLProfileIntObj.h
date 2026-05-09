#ifndef kbpKLProfileIntObj_h
#define kbpKLProfileIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kbpKLProfileIntObj
//

// Begin local includes
#include <kbpKProfileIntObj.h>
#include <kbpCLbeamProfile.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kbpKLProfileIntObj : public kbpKProfileIntObj
{
public:
    kbpKLProfileIntObj( const kbpKBeamProfileShortcut& shortcut );
    virtual ~kbpKLProfileIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

	omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetA() const;
    omuPrimitive* GetB() const;
    omuPrimitive* GetT1() const;
    omuPrimitive* GetT2() const;
	omuPrimitive* GetOffSet1() const;
	omuPrimitive* GetOffSet2() const;


    static const char* TypeName();
    static kbpCLbeamProfile* ConstructObject( omuArguments& args, QString& name, bool usename = false );

protected:

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[7];
};

#endif // kbpKLProfileIntObj_h
