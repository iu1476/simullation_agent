/*   -*- mode: c++ -*-   */
#ifndef kfdCAnalyticalField_h
#define kfdCAnalyticalField_h

// Includes
// Begin local includes
#include <clsUid.h>
#include <cowArrayCOW.h>
#include <dtmCDatumRef.h>
#include <kfdCField.h>

// Forward declarations
class clsWriteVisitor;
class clsReadVisitor;
class clsClassRegistrar;

// Class definition
class kfdCAnalyticalField : public kfdCField
{
public:
    kfdCAnalyticalField();
    virtual kfdCAnalyticalField* Copy() const;

    // Services
    virtual void AssertValid() const;     // Consistency check

    // Data members
    dtmCDatumRef csys;
    QString csysPartName;

    static const char* constructorCmd();
    static const char* analyticalFieldCmd();
    static const char* containerCmd();

    static const char* csysCmd();
    static const char* csysPartNameCmd();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kfdCAnalyticalField(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    // To allow this to inherit from kfdCField and
    // still be the object held by the container instead of the base class.
    static void CowDtor(clsIntCOW* cow);

private:
    clsUid m_ClsUid;
};

COWARRAYCOW2_DECL(kfdCAnalyticalField, cowVirtual);

#endif /* kfdCAnalyticalField_h */