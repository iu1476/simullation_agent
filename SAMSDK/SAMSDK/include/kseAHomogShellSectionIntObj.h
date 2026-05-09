#ifndef kseAHomogeneousShellSectionIntObj_h
#define kseAHomogeneousShellSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseAHomogeneousShellSectionIntObj
//

// Begin local includes
#include <kseAGeometryShellSectionIntObj.h>
#include <kseCHomogenousShellSection.h>

class kseAHomogeneousShellSectionIntObj: public kseAGeometryShellSectionIntObj
{
  public:
    kseAHomogeneousShellSectionIntObj(const kseCSectionShortcut& shortcut);
    virtual ~kseAHomogeneousShellSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetThickness() const;
    omuPrimitive* GetNumIntPts() const;
    omuPrimitive* GetMaterial() const;

    void DeleteMember(const QString&) const;
    static const char* TypeName();
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    static kseCHomogenousShellSection* ConstructObject(omuArguments& args, QString& name, bool usename = false);


  private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[4];
};

#endif // kseAHomogeneousShellSectionIntObj_h
