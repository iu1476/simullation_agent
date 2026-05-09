/*   -*- mode: c++ -*-   */
#ifndef omuAttributeErrorExceptions_h
#define omuAttributeErrorExceptions_h

// Begin local includes

#include <QString>
#include <nexCommandException.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

enum omuAttribErrorEnm
{
    omu_ALL_READ_ONLY,
    omu_READ_ONLY,
    omu_NOT_FOUND
};

class omuAttributeErrorException : public nexCommandException
{
private:
    omuAttribErrorEnm     m_ErrorType;
    QString             m_Attribute;

public:

    omuAttributeErrorException(omuAttribErrorEnm ae, const QString& att)
        : m_ErrorType(ae), m_Attribute(att)
    { }

    virtual ~omuAttributeErrorException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    omuAttribErrorEnm ErrorType() const { return m_ErrorType; }
    QString         Attribute() const { return m_Attribute; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

public:

    // Messaging/Database interface
    omuAttributeErrorException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif /* omuAttributeErrorExceptions_h */