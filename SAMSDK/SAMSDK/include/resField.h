#ifndef resField_h
#define resField_h

// Begin local includes
#include <QString>
#include <utfResEnum.h>
#include <resFieldDescription.h>
#include <resFieldDescriptionShortcut.h>
#include <cowArrayCOW.h>

#include <typTypeTag.h>

#include <clsUid.h>
#include <resDatumOrientation.h> // Work around xlC bug on lnxpwr
// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class odiKFieldData;

class resField
{
public:

    const resFieldDescription& ConstFieldDescription() const;
    resFieldDescription& FieldDescription();

    resField(resFieldDescription* fieldDescription);
    resField(const resFieldDescriptionShortcut& fieldDescription);

    resField();

    virtual ~resField();

    // Shortcuts to information in the field description object
    resDataTypeEnm Type() const;
    const QString& Variable() const;
    const QString& Description() const;
    const resInvariant& Invariant() const;
    int NumInvariant() const;

    bool AsShortcut() const { return asShortcut; }

    resStorageTypeEnm StorageType() const { return storageType; }

    void SetStorageType(resStorageTypeEnm store) { storageType = store; }

    int Key() const { return key; }

    virtual resField* Copy() const;
    virtual void SetOrientation(const resField& orientation);

    // For dynamic casting only
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    virtual void Allocate() = 0;

    virtual resField* UnaryNegative() const = 0;
    virtual resField* opAbs() const = 0;
    virtual resField* opAmplitude() const = 0;
    virtual resField* opPhase() const = 0;
    virtual resField* opReal() const = 0;
    virtual resField* opImag() const = 0;

    virtual resField* GetTransformed(const resDatumOrientation& cSys) const;


protected:

    resStorageTypeEnm storageType; // 8, 2
    int key; // 12, 3
    resFieldDescriptionCOW desc; // 16
    resFieldDescriptionShortcut description; // 32
    bool asShortcut; // 64

    void BaseFieldCopy(const resField&);

public: // Database interface
    resField(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(resField, cowVirtual);

#endif // #ifndef resField_h