#ifndef kmaKElasticIntObj_h
#define kmaKElasticIntObj_h
///////////////////////////////////////////////////////////////////////////////
// kmaKElasticIntObj
//

// Begin local includes
#include <kmaCElastic.h>
#include <kmaKMaterialOptionIntObj.h>
#include <kmaCTypeTable.h>
#include <basShortcut.h>

// Shortcut declarations
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterialOption, kmaCMaterialOption, 98676, kmaKFailStressInElasticShortcut);
basMEMBER_SHORTCUT_DECL_ADD(kmaCMaterialOption, kmaCMaterialOption, 93707, kmaKFailStrainInElasticShortcut);


class kmaKElasticIntObj : public kmaKMaterialOptionIntObj
{
public:
    kmaKElasticIntObj(const kmaKMaterialOptionShortcut& shortcut);
    kmaKElasticIntObj();
    kmaKElasticIntObj(const kmaKElasticIntObj& copy);
    kmaKElasticIntObj(omuArguments&);
    virtual ~kmaKElasticIntObj();
    virtual omuPrimitive* Copy() const;

    // Method functions

    omuPrimitive* FailStress(omuArguments&);
    omuPrimitive* FailStrain(omuArguments&);
    omuPrimitive* SetValues(omuArguments&);

    // Member functions
    omuPrimitive* GetType() const;
    omuPrimitive* GetNoCompression() const;
    omuPrimitive* GetNoTension() const;
    omuPrimitive* GetTemperatureDependency() const;
    omuPrimitive* GetDependencies() const;
    omuPrimitive* GetModuli() const;
    omuPrimitive* GetTable() const;
    omuPrimitive* GetFailStress() const;
    omuPrimitive* GetFailStrain() const;

    void DeleteMember(const QString&) const;
    static const char* TypeName();
    const kmaCElastic* GetPointer() const { return (kmaCElastic*)pointer; }
    void SetPointer(kmaCElastic* ptr) { pointer = ptr; }
    virtual QString FullRepr() const;
    virtual omuPrimWrapper* ConstGetWrapper() const;

    static kmaCElastic* ConstructObject(omuArguments& args);


private:
    static omuInterfaceObj::methodTable methods[4];
    static omuInterfaceObj::memberTable members[10];
};

#endif // kmaKElasticIntObj_h