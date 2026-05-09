/*   -*- mode: c++ -*-   */
#ifndef odbExceptions_h
#define odbExceptions_h

// Begin local includes

#include <nexCommandException.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


typedef nexException odbBaseException;

//////// class odbException ////////

enum odbErrorNoEnm
{
    odb_INCORRECT_VERSION,
    odb_MORE_RECENT_VERSION,
    odb_UPGRADE_FAILED,
    odb_UPGRADE_REQUIRED_FAILED,
    odb_NOT_ENOUGH_DISK_SPACE,
    odb_UPGRADE_NOT_SUPPORTED,
    odb_TEXT_MESSAGE,
    odb_INVALID_VERSION
};

class odbException : public nexCommandException
{
private:
    QString m_FileName; // 56, 7; 64, 8
    QString m_ErrMsg; // 80, 10; 88, 11
    odbErrorNoEnm m_ErrorNo; // 72, 18
    int m_VersionNumber; // 96, 24
    int m_SAMVersion; // 100, 25
    bool m_ReadOnly; // 104

public:

    odbException(
        odbErrorNoEnm error, 
        const QString& errMsg
    )
        :   nexCommandException(),
            m_ErrorNo(error), 
            m_ErrMsg(errMsg),
            m_VersionNumber(0), 
            m_SAMVersion(0), 
            m_ReadOnly(true)
    {

    }

    odbException(
        const QString& filename, 
        odbErrorNoEnm error
    )
        :   nexCommandException(), 
            m_FileName(filename), 
            m_ErrorNo(error),
            m_VersionNumber(0), 
            m_SAMVersion(0), 
            m_ReadOnly(true)
    {

    }

    odbException(
        const QString& filename, 
        odbErrorNoEnm error,
        int version
    )
        :   nexCommandException(), 
            m_FileName(filename), 
            m_ErrorNo(error),
            m_VersionNumber(version), 
            m_SAMVersion(0), 
            m_ReadOnly(true)
    {

    }

    odbException(
        const QString& filename, 
        odbErrorNoEnm error,
        const QString& errMsg
    )
        :   nexCommandException(),
            m_FileName(filename), 
            m_ErrorNo(error), 
            m_ErrMsg(errMsg),
            m_VersionNumber(0), 
            m_SAMVersion(0), 
            m_ReadOnly(true)
    {

    }

    odbException(odbErrorNoEnm error)
        : nexCommandException(),
        m_ErrorNo(error), m_VersionNumber(0), m_SAMVersion(0), m_ErrMsg(), m_ReadOnly(true)
    { }

    odbException(const QString& filename, odbErrorNoEnm error,
        int version, int abaqusVersion)
        : nexCommandException(), m_FileName(filename), m_ErrorNo(error),
        m_VersionNumber(version), m_SAMVersion(abaqusVersion),
        m_ReadOnly(true)
    { }

    odbException(const QString& filename, odbErrorNoEnm error,
        int version, int abaqusVersion, bool readOnlyFlag)
        : nexCommandException(), m_FileName(filename), m_ErrorNo(error),
        m_VersionNumber(version), m_SAMVersion(abaqusVersion),
        m_ReadOnly(readOnlyFlag)
    { }

    odbException(const QString& filename, odbErrorNoEnm error,
        const QString& errMsg, int version, int abaqusVersion)
        : nexCommandException(), m_FileName(filename), m_ErrorNo(error), m_ErrMsg(errMsg),
        m_VersionNumber(version), m_SAMVersion(abaqusVersion), m_ReadOnly(true)
    { }

    int MajorReleaseVersion(const int&) const;

    int MinorReleaseVersion(const int&) const;

    QString SAMCAEReleaseVersion() const;

    QString CurrentCAEReleaseVersion() const;

    virtual ~odbException();

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString FileName() const { return m_FileName; }
    odbErrorNoEnm ErrorNo() const { return m_ErrorNo; }
    const QString& ErrMsg() const { return m_ErrMsg; }
    int VersionNumber() const { return m_VersionNumber; }
    int SAMVersion() const { return m_SAMVersion; }
    bool IsReadOnly() const { return m_ReadOnly; }

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

public:

    // Messaging/Database interface
    odbException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif /* odbExceptions_h */