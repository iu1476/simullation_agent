/*   -*- mode: c++ -*-   */
#ifndef kmaCMaterialOption_h
#define kmaCMaterialOption_h

// Includes

// Begin local includes

#include <cowArrayCOW.h>
#include <typTypeTag.h>
#include <clsUid.h>
#include <clsIntCOW.h>
#include <idbUtils.h>

// Forward declarations
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
class kmaCMaterialOption
{

public:

    kmaCMaterialOption();
    virtual ~kmaCMaterialOption();

    virtual kmaCMaterialOption* Copy() const = 0;

    virtual void AssertValid() const = 0;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    kmaCMaterialOption* DeepCopy() const {
        return (kmaCMaterialOption*)DDBDeepCopyPtr(this, DynTypeId());
    }

    bool IsA(typTypeTag) const;

public: // Database interface
    kmaCMaterialOption(const clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(kmaCMaterialOption, cowVirtual);

#endif
