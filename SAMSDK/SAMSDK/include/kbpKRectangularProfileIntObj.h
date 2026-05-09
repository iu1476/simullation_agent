#ifndef kbpKRectangularProfileIntObj_h
#define kbpKRectangularProfileIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kbpKRectangularProfileIntObj
//

// Begin local includes
#include <kbpKProfileIntObj.h>
#include <kbpCRectangularbeamProfile.h>
#include <omuInterfaceObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kbpKRectangularProfileIntObj : public kbpKProfileIntObj
{
public:
    kbpKRectangularProfileIntObj( const kbpKBeamProfileShortcut& shortcut );
    virtual ~kbpKRectangularProfileIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

	omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetA() const;
    omuPrimitive* GetB() const;

    static const char* TypeName();
    static kbpCRectangularbeamProfile* ConstructObject( omuArguments& args, QString& name, bool usename = false );

protected:

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[3];
};

#endif // kbpK_RectangularProfileIntObj_h
