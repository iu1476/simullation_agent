#ifndef kmaKDampingIntObj_h
#define kmaKDampingIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kmaKDampingIntObj
//

// Begin local includes
#include <kmaCDamping.h>
#include <kmaKMaterialOptionIntObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kmaKDampingIntObj : public kmaKMaterialOptionIntObj
{
public:
    kmaKDampingIntObj(const kmaKMaterialOptionShortcut& shortcut);
    kmaKDampingIntObj();
    kmaKDampingIntObj(const kmaKDampingIntObj& copy);
    kmaKDampingIntObj(omuArguments&);
    virtual ~kmaKDampingIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetAlpha() const;
    omuPrimitive* GetBeta() const;
    omuPrimitive* GetComposite() const;
    omuPrimitive* GetStructural() const;

    static const char* TypeName();
    const kmaCDamping* GetPointer() const { return (kmaCDamping*)pointer; }
    void SetPointer(kmaCDamping* ptr) { pointer = ptr; }
    virtual QString FullRepr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kmaCDamping* ConstructObject(omuArguments& args);


private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[5];
};

#endif // kmaKDampingIntObj_h