#ifndef kseKMPCSectionIntObj_h
#define kseKMPCSectionIntObj_h

// Begin local includes
#include <kseCMPCSection.h>
#include <kseKSectionIntObj.h>
#include <kseCTypeTable.h>
#include <basShortcut.h>

// Shortcut declarations
class kseKMPCSectionIntObj: public kseKSectionIntObj
{
public:
    kseKMPCSectionIntObj(const kseKSectionShortcut& shortcut);
    virtual ~kseKMPCSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions
    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetMPCType() const;
    omuPrimitive* GetUserMode() const;
    omuPrimitive* GetUserType() const;
    omuPrimitive* GetScalingData() const;

    static const char* TypeName();
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kseCMPCSection* ConstructObject(omuArguments& args, QString& name, bool usename = false);
};

#endif // kseKMPCSectionIntObj_h
