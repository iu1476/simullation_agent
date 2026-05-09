#ifndef kseKShellSectionIntObj_h
#define kseKShellSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseKShellSectionIntObj
//

// Begin local includes
#include <kseCShellSection.h>
#include <kseKSectionIntObj.h>
#include <kseCTypeTable.h>
#include <basShortcut.h>

// Shortcut declarations
basMEMBER_SHORTCUT_DECL_ADD(kseCSection, kseCTransverseShearShell, 173886, kseKTransverseShearShellInShellSectionShortcut);


class kseKShellSectionIntObj : public kseKSectionIntObj
{
public:
    kseKShellSectionIntObj(const kseKSectionShortcut& shortcut);
    virtual ~kseKShellSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* TransverseShear(omuArguments&);

    // Member functions
    omuPrimitive* GetTransverseShear() const;

    void DeleteMember(const QString&) const;
    static const char* TypeName();
    virtual omuPrimWrapper* ConstGetWrapper() const { return 0; }


private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[2];
};

#endif // kseKShellSectionIntObj_h