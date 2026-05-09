#ifndef kmaKFailStressIntObj_h
#define kmaKFailStressIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kmaKFailStressIntObj
//

// Begin local includes
#include <kmaCFailStress.h>
#include <kmaKMaterialOptionIntObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kmaKFailStressIntObj : public kmaKMaterialOptionIntObj
{
public:
    kmaKFailStressIntObj(const kmaKMaterialOptionShortcut& shortcut);
    kmaKFailStressIntObj();
    kmaKFailStressIntObj(const kmaKFailStressIntObj& copy);
    kmaKFailStressIntObj(omuArguments&);
    virtual ~kmaKFailStressIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetTemperatureDependency() const;
    omuPrimitive* GetDependencies() const;
    omuPrimitive* GetTable() const;

    static const char* TypeName();
    const kmaCFailStress* GetPointer() const { return (kmaCFailStress*)pointer; }
    void SetPointer(kmaCFailStress* ptr) { pointer = ptr; }
    virtual QString FullRepr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kmaCFailStress* ConstructObject(omuArguments& args);

private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[4];
};

#endif // kmaKFailStressIntObj_h