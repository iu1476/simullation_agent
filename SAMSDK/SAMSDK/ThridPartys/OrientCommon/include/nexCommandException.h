/* -*- mode: c++ -*- */
#ifndef nexCommandException_h
#define nexCommandException_h

//
// Includes
//

// Begin local includes

#include <QString>
#include <nexException.h>
#include <typTypeTag.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class nexCommandException : public nexException
{

public:

    // d3efault is to call JournalMessage()
    virtual QString AsString() const;

    virtual ~nexCommandException();

    virtual void Propagate() const = 0;
    virtual nexException* Copy() const = 0;

    virtual void SetTraceback(QString);
    virtual QString GetTraceback();

    virtual QString JournalMessage() const = 0;
    virtual QString PythonType() const = 0;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();




protected:
    nexCommandException() { }

public:

    // Messaging/Database interface
    nexCommandException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
    QString m_traceback;
};

#endif  // #ifdef nexCommandException_h
