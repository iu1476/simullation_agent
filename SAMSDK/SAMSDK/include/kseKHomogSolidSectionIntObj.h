#ifndef kseKHomogeneousSolidSectionIntObj_h
#define kseKHomogeneousSolidSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseKHomogeneousSolidSectionIntObj
//

// Begin local includes
#include <kseCHomogenousSolidSection.h>
#include <kseKSolidSectionIntObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kseKHomogeneousSolidSectionIntObj: public kseKSolidSectionIntObj
{
  public:
    kseKHomogeneousSolidSectionIntObj(const kseKSectionShortcut& shortcut);
    virtual ~kseKHomogeneousSolidSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

	omuPrimitive* SetValues(omuArguments&);

    // Member functions
    //omuPrimitive* GetThickness() const;
    omuPrimitive* GetMaterial() const;

    static const char* TypeName();
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kseCHomogenousSolidSection* ConstructObject(omuArguments& args, QString& name, bool usename = false);


  private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[3];
};

#endif // kseK_HomogeneousSolidSectionIntObj_h
