/*   -*- mode: c++ -*-   */
#ifndef kfdCDiscreteField_h
#define kfdCDiscreteField_h

// Includes

// Begin local includes
#include <clsTypeAdapter.h>
#include <clsUid.h>
#include <clsxp1DArrayListDouble.h>
#include <cowArrayCOW.h>
#include <cowCOW.h>
#include <QString>
#include <dtuDatumEnums.h>
#include <kfdCDataTable.h>
#include <kfdCField.h>
#include <omuPrimEnum.h>
#include <typTypeTag.h>

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Class definition
class kfdCDiscreteField : public kfdCField
{
public:
    kfdCDiscreteField();
    virtual kfdCDiscreteField* Copy() const;

    enum locationEnum
    {
        NODES,
        ELEMENTS,
        INTEGRATION_POINT,
        ELEMENT_NODES
    };

    enum discreteFieldTypeEnum
    {
        SCALAR,
        ORIENTATION,
        PRESCRIBEDCONDITION_DOF,
    };

    // Services
    virtual void AssertValid() const;     // Consistency check
    bool IsPartLevel() const;
    bool IsAssemblyLevel() const;

    // Data members
    locationEnum location; // 32, 8
    discreteFieldTypeEnum fieldType; // 36, 9 
    bool useDefaults, partLevelOrientation; // 40, 40; 41, 41
    int dataWidth; // 44, 11
    clsxp1DArrayListDouble defaultValues; // 48
    kfdCDataTableList data; // 96
    dtuDatumCsysType orientationType; // 144, 36

    static const char* constructorCmd();
    static const char* discreteFieldCmd();
    static const char* containerCmd();
    static const char* locationCmd();
    static const char* dataWidthCmd();
    static const char* defaultValuesCmd();
    static const char* dataCmd();
    static const char* orientationTypeCmd();
    static const char* fieldTypeCmd();
    static const char* partLevelOrientationCmd();

    // Default methods
    static inline locationEnum locationDefault();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kfdCDiscreteField(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    // To allow this to inherit from kfdCField and
    // still be the object held by the container instead of the base class.
    static void CowDtor(clsIntCOW* cow);

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(kfdCDiscreteField, cowVirtual);

typedef omuPrimEnum<kfdCDiscreteField::locationEnum, 1> kfdCDiscreteFieldLocationConst;
typedef omuPrimEnum<kfdCDiscreteField::discreteFieldTypeEnum, 1> kfdCDiscreteFieldTypeConst;

// Default methods implementation
inline kfdCDiscreteField::locationEnum kfdCDiscreteField::locationDefault()
{
    return kfdCDiscreteField::ELEMENTS;
}

#endif