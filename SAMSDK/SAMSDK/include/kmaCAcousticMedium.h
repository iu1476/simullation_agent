#ifndef kmaCAcousticMedium_h
#define kmaCAcousticMedium_h
///////////////////////////////////////////////////////////////////////////////
// kmaCAcousticMedium
//
// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

// System include
#include <float.h>

// Begin local includes
#include <kmaCMaterialOption.h>
#include <kmaCMaterialTable.h>
#include <cowArrayCOW.h>
#include <clsIntCOW.h>
#include <clsUid.h>

class kmaCAcousticMedium : public kmaCMaterialOption
{
public:
    kmaCAcousticMedium();
    // Methods
    virtual void AssertValid() const;

    // Default methods
    static inline bool acousticVolumetricDragDef();
    static inline bool temperatureDependencyBDef();
    static inline bool temperatureDependencyVDef();
    static inline int dependenciesBDef();
    static inline int dependenciesVDef();
    // command string methods
    static const char* acousticVolumetricDragCmd();
    static const char* temperatureDependencyBCmd();
    static const char* temperatureDependencyVCmd();
    static const char* dependenciesBCmd();
    static const char* dependenciesVCmd();
    static const char* bulkTableCmd();
    static const char* volumetricTableCmd();
    static const char* setValuesCmd();
    static const char* constructorCmd();

    virtual kmaCMaterialOption* Copy() const;

    // ODB database interface
    kmaCAcousticMedium(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // Data members
    bool acousticVolumetricDrag;
    bool temperatureDependencyB;
    bool temperatureDependencyV;
    int dependenciesB;
    int dependenciesV;
    kmaCMaterialTable bulkTable;
    kmaCMaterialTable volumetricTable;

private:
    clsUid m_ClsUid; // ODB database id
};

COWARRAYCOW_DECL(kmaCAcousticMedium);

// Default methods implementation
inline bool
kmaCAcousticMedium::acousticVolumetricDragDef()
{
    return false;
}

inline bool
kmaCAcousticMedium::temperatureDependencyBDef()
{
    return false;
}

inline bool
kmaCAcousticMedium::temperatureDependencyVDef()
{
    return false;
}

inline int
kmaCAcousticMedium::dependenciesBDef()
{
    return 0;
}

inline int
kmaCAcousticMedium::dependenciesVDef()
{
    return 0;
}

#endif // kmaC_AcousticMedium_h
