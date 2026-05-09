#ifndef kseKTrussSectionIntObj_h
#define kseKTrussSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseKTrussSectionIntObj
//

// Begin local includes
#include <kseCTrussSection.h>
#include <kseKSectionIntObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kseKTrussSectionIntObj : public kseKSectionIntObj
{
public:
    kseKTrussSectionIntObj(const kseKSectionShortcut& shortcut);
    virtual ~kseKTrussSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetArea() const;
    omuPrimitive* GetMaterial() const;

    static const char* TypeName();
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kseCTrussSection* ConstructObject(omuArguments& args, QString& name, bool usename = false);


private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[3];
};

#endif // kseKTrussSectionIntObj_h