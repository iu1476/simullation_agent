#ifndef kseKAcousticBemSectionIntObj_h
#define kseKAcousticBemSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// 
//

// Begin local includes
#include <kseCAcousticBemSection.h>
#include <kseKGeometryShellSectionIntObj.h>
#include <kseCTypeTable.h>
#include <basShortcut.h>

// Shortcut declarations
//basMEMBER_SHORTCUT_DECL_ADD(kseCSection, kseCRebarLayers, 88501, kseKRebarLayersInGeometryShellSectionShortcut);
//basMEMBER_SHORTCUT_DECL_ADD(kseCSection, kseCTransverseShearShell, 173886, kseKTransverseShearShellInShellSectionShortcut);


class kseKAcousticBemSectionIntObj : public kseKGeometryShellSectionIntObj
{
public:
    kseKAcousticBemSectionIntObj(const kseKSectionShortcut& shortcut);
    virtual ~kseKAcousticBemSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions
    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    //omuPrimitive* GetThickness() const;
    //omuPrimitive* GetNumIntPts() const;
    omuPrimitive* GetMaterial() const;

    void DeleteMember(const QString&) const;
    static const char* TypeName();
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kseCAcousticBemSection* ConstructObject(omuArguments& args, QString& name, bool usename = false);


private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[4];
};

#endif // kseKAcousticBemSectionIntObj_h