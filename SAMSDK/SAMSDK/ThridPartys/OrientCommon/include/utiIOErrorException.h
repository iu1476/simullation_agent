/*   -*- mode: c++ -*-   */
#ifndef utiIOErrorException_h
#define utiIOErrorException_h

// Begin local includes

#include <qstring.h>
#include <nexCommandException.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

class utiIOErrorException : public nexCommandException
{
private:
    QString m_Function; // 56, 7; 64, 8
    int m_ErrorNo; // 72, 18
    QString m_FuncData; // 80, 10; 88, 11

public:

    utiIOErrorException(const QString& func, int err)
        : m_Function(func), m_ErrorNo(err)
    { }

    utiIOErrorException(const QString& func, int err, const QString& fd)
        : m_Function(func), m_ErrorNo(err), m_FuncData(fd)
    { }

    virtual ~utiIOErrorException();

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString     Function() const { return m_Function; }
    int            ErrorNo() const { return m_ErrorNo; }
    QString     FuncData() const { return m_FuncData; }

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
public:

    // Messaging/Database interface
    utiIOErrorException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif /* utiIOErrorException_h */