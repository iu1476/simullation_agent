#ifndef kmaKUserMaterialIntObj_h
#define kmaKUserMaterialIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kmaKUserMaterialIntObj
//

// Begin local includes
#include <kmaCUserMaterial.h>
#include <kmaKMaterialOptionIntObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kmaKUserMaterialIntObj : public kmaKMaterialOptionIntObj
{
public:
    kmaKUserMaterialIntObj(const kmaKMaterialOptionShortcut& shortcut);
    kmaKUserMaterialIntObj();
    kmaKUserMaterialIntObj(const kmaKUserMaterialIntObj& copy);
    kmaKUserMaterialIntObj(omuArguments&);
    virtual ~kmaKUserMaterialIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetType() const;
    omuPrimitive* GetUnsymm() const;
    omuPrimitive* GetMechanicalConstants() const;
    omuPrimitive* GetThermalConstants() const;

    static const char* TypeName();
    const kmaCUserMaterial* GetPointer() const { return (kmaCUserMaterial*)pointer; }
    void SetPointer(kmaCUserMaterial* ptr) { pointer = ptr; }
    virtual QString FullRepr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kmaCUserMaterial* ConstructObject(omuArguments& args);


private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[5];
};

#endif // kmaKUserMaterialIntObj_h