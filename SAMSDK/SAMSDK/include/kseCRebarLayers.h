#ifndef kseCRebarLayers_h
#define kseCRebarLayers_h
///////////////////////////////////////////////////////////////////////////////
// kseCRebarLayers
//

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kseCLayerProperties.h>
#include <kseCLayerPropertiesList.h>
#include <omuPrimEnum.h>
#include <typTypeTag.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>


class kseCRebarLayers
{
public:
    kseCRebarLayers();
    // Enumerations
    enum RebarSpacingEnm 
    {
        CONSTANT,
        ANGULAR,
        LIFT_EQUATION
    };
    // Methods
    virtual void AssertValid() const;

    // Default methods
    // command string methods
    static const char* rebarSpacingCmd();
    static const char* layerTableCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kseCRebarLayers* Copy() const;


    // ODB database interface
    kseCRebarLayers(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
    // Data members
    RebarSpacingEnm rebarSpacing;
    kseCLayerPropertiesList layerTable;

private:
    clsUid m_ClsUid; // ODB database id

};

COWARRAYCOW2_DECL(kseCRebarLayers, cowVirtual);

typedef omuPrimEnum<kseCRebarLayers::RebarSpacingEnm, 1> kseCRebarLayersRebarSpacingConst;

// Default methods implementation
#endif // kseCRebarLayers_h