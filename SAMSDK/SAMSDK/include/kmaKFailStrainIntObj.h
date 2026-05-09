#ifndef kmaKFailStrainIntObj_h
#define kmaKFailStrainIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kmaKFailStrainIntObj
//

// Begin local includes
#include <kmaCFailStrain.h>
#include <kmaKMaterialOptionIntObj.h>
#include <basShortcut.h>

// Shortcut declarations

class kmaKFailStrainIntObj : public kmaKMaterialOptionIntObj
{
public:
    kmaKFailStrainIntObj(const kmaKMaterialOptionShortcut& shortcut);
    kmaKFailStrainIntObj();
    kmaKFailStrainIntObj(const kmaKFailStrainIntObj& copy);
    kmaKFailStrainIntObj(omuArguments&);
    virtual ~kmaKFailStrainIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetTemperatureDependency() const;
    omuPrimitive* GetDependencies() const;
    omuPrimitive* GetTable() const;

    static const char* TypeName();
    const kmaCFailStrain* GetPointer() const { return (kmaCFailStrain*)pointer; }
    void SetPointer(kmaCFailStrain* ptr) { pointer = ptr; }
    virtual QString FullRepr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kmaCFailStrain* ConstructObject(omuArguments& args);


private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[4];
};

#endif // kmaKFailStrainIntObj_h