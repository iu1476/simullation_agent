#ifndef kseAHomogeneousSolidSectionIntObj_h
#define kseAHomogeneousSolidSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseAHomogeneousSolidSectionIntObj
//

// Begin local includes
#include <kseASolidSectionIntObj.h>
#include <kseCHomogenousSolidSection.h>

class kseAHomogeneousSolidSectionIntObj: public kseASolidSectionIntObj
{
  public:
    kseAHomogeneousSolidSectionIntObj(const kseCSectionShortcut& shortcut);
    virtual ~kseAHomogeneousSolidSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetThickness() const;
    omuPrimitive* GetMaterial() const;

    static const char* TypeName();
    const omuShortcutBase& BaseShortcutGetABC() const { return shortcut; }
    static kseCHomogenousSolidSection* ConstructObject(omuArguments& args, QString& name, bool usename = false);


  private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[3];
};

#endif // kseAHomogeneousSolidSectionIntObj_h
