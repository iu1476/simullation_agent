#ifndef kseKSolidSectionIntObj_h
#define kseKSolidSectionIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kseKSolidSectionIntObj
//

// Begin local includes
#include <kseCSolidSection.h>
#include <kseKSectionIntObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kseKSolidSectionIntObj: public kseKSectionIntObj
{
  public:
    kseKSolidSectionIntObj(const kseKSectionShortcut& shortcut);
    virtual ~kseKSolidSectionIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions


    // Member functions

    static const char* TypeName();
    virtual omuPrimWrapper* ConstGetWrapper() const { return 0; }


  private:
    static omuInterfaceObj::methodTable methods[1];
    static omuInterfaceObj::memberTable members[1];
};

#endif // kseKSolidSectionIntObj_h
