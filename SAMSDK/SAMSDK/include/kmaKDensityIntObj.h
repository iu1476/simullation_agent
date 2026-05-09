#ifndef kmaKDensityIntObj_h
#define kmaKDensityIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kmaKDensityIntObj
//

// Begin local includes
#include <kmaCDensity.h>
#include <kmaKMaterialOptionIntObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kmaKDensityIntObj : public kmaKMaterialOptionIntObj
{
public:
    kmaKDensityIntObj(const kmaKMaterialOptionShortcut& shortcut);
    kmaKDensityIntObj();
    kmaKDensityIntObj(const kmaKDensityIntObj& copy);
    kmaKDensityIntObj(omuArguments&);
    virtual ~kmaKDensityIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetTemperatureDependency() const;
    omuPrimitive* GetDependencies() const;
    omuPrimitive* GetTable() const;

    static const char* TypeName();
    const kmaCDensity* GetPointer() const { return (kmaCDensity*)pointer; }
    void SetPointer(kmaCDensity* ptr) { pointer = ptr; }
    virtual QString FullRepr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kmaCDensity* ConstructObject(omuArguments& args);
	void DeleteMember(const QString&) const;


private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[4];
};

#endif // kmaKDensityIntObj_h