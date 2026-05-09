#ifndef kseKGeometryShellSectionIntObj_h
#define kseKGeometryShellSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseKGeometryShellSectionIntObj
//

// Begin local includes
#include <kseCGeometryShellSection.h>
#include <kseKShellSectionIntObj.h>
#include <kseCTypeTable.h>
#include <basShortcut.h>

// Shortcut declarations
basMEMBER_SHORTCUT_DECL_ADD(kseCSection, kseCRebarLayers, 88501, kseKRebarLayersInGeometryShellSectionShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kseCSection, kseCTransverseShearShell, 173886, kseKTransverseShearShellInShellSectionShortcut);


class kseKGeometryShellSectionIntObj : public kseKShellSectionIntObj
{
public:
    kseKGeometryShellSectionIntObj(const kseKSectionShortcut& shortcut);
    virtual ~kseKGeometryShellSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* RebarLayers(omuArguments&);
    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetThicknessType() const;
    omuPrimitive* GetPreIntegrate() const;
    omuPrimitive* GetPoissonDefinition() const;
    omuPrimitive* GetPoisson() const;
    omuPrimitive* GetIntegrationRule() const;
    omuPrimitive* GetTemperature() const;
    omuPrimitive* GetIdealization() const;
    omuPrimitive* GetNTemp() const;
    omuPrimitive* GetThicknessModulus() const;
    omuPrimitive* GetUseDensity() const;
    omuPrimitive* GetDensity() const;
    omuPrimitive* GetThicknessField() const;
    omuPrimitive* GetRebarLayers() const;
    omuPrimitive* GetNodalThicknessField() const;

    void DeleteMember(const QString&) const;
    static const char* TypeName();
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kseCGeometryShellSection* ConstructObject(omuArguments& args, QString& name, bool usename = false);

private:
};

#endif // kseKGeometryShellSectionIntObj_h