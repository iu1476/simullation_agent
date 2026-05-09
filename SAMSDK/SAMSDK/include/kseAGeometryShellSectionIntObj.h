#ifndef kseAGeometryShellSectionIntObj_h
#define kseAGeometryShellSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseAGeometryShellSectionIntObj
//

// Begin local includes
#include <kseAShellSectionIntObj.h>
#include <kseCGeometryShellSection.h>

class kseAGeometryShellSectionIntObj : public kseAShellSectionIntObj
{
public:
    kseAGeometryShellSectionIntObj(const kseCSectionShortcut& shortcut);
    virtual ~kseAGeometryShellSectionIntObj();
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
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    static kseCGeometryShellSection* ConstructObject(omuArguments& args, QString& name, bool usename = false);


private:
    static omuInterfaceObj::methodTable methods[3];
    static omuInterfaceObj::memberTable members[15];
};

#endif // kseAGeometryShellSectionIntObj_h