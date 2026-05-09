#ifndef kmaKAcousticMediumIntObj_h
#define kmaKAcousticMediumIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kmaKAcousticMediumIntObj
//

// Begin local includes
#include <kmaCAcousticMedium.h>
#include <kmaKMaterialOptionIntObj.h>
#include <basShortcut.h>

// Shortcut declarations


class kmaKAcousticMediumIntObj : public kmaKMaterialOptionIntObj
{
public:
    kmaKAcousticMediumIntObj(const kmaKMaterialOptionShortcut& shortcut);
    kmaKAcousticMediumIntObj();
    kmaKAcousticMediumIntObj(const kmaKAcousticMediumIntObj& copy);
    kmaKAcousticMediumIntObj(omuArguments&);
    virtual ~kmaKAcousticMediumIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetAcousticVolumetricDrag() const;
    omuPrimitive* GetTemperatureDependencyB() const;
    omuPrimitive* GetTemperatureDependencyV() const;
    omuPrimitive* GetDependenciesB() const;
    omuPrimitive* GetDependenciesV() const;
    omuPrimitive* GetBulkTable() const;
    omuPrimitive* GetVolumetricTable() const;

    static const char* TypeName();
    const kmaCAcousticMedium* GetPointer() const { return (kmaCAcousticMedium*)pointer; }
    void SetPointer(kmaCAcousticMedium* ptr) { pointer = ptr; }
    virtual QString FullRepr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kmaCAcousticMedium* ConstructObject(omuArguments& args);


private:
    static omuInterfaceObj::methodTable methods[2];
    static omuInterfaceObj::memberTable members[8];
};

#endif // kmaK_AcousticMediumIntObj_h