/*   -*- mode: c++ -*-   */
#ifndef kfdCField_h
#define kfdCField_h

// Includes
#include <QString>
// Begin local includes
#include <clsUid.h>
#include <typTypeTag.h>
// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// Class definition
class kfdCField
{
public:
    kfdCField();

    // Methods
    // Services
    virtual void AssertValid() const;      // Consistency checking

    // Static data members
    static const char* nameCmd();
    static const char* typeNameCmd();
    static const char* setValuesCmd();
    static const char* descriptionCmd();
    static const char* allFieldsCmd();

    // data members
    QString description;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // DDB persistence
    kfdCField(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

private:
    clsUid m_ClsUid;
};

#endif /* kfdCField_h */