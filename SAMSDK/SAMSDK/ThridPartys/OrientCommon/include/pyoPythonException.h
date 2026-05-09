/*   -*- mode: c++ -*-   */
#ifndef pyoPythonErrorExceptions_h
#define pyoPythonErrorExceptions_h

// Begin local includes

#include <qstring.h>
#include <nexCommandException.h>
#include <typTypeTag.h>
#include <Python.h>
#include <clsUid.h>

// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Internaly the exception is represented as a pair of  strings,
// however the strings are really pickled representations of the
// python exception type and value.
//

class pyoPythonErrorException : public nexCommandException
{
private:
    // Pickled type and value use where possible
    QString        m_PickledType; // 56, 7; 64, 8
    QString        m_PickledValue; // 72, 9; 80, 10

    // String values used in the report 
    QString        m_StrType; // 88, 11; 96, 12
    QString        m_StrValue; // 104, 13; 112, 14

public:

    // This constructor takes the python type and value. This
    // constructor should be used when converting a python
    // exception to a C++ exception.
    pyoPythonErrorException(const PyObject* type, const PyObject* value);

    virtual ~pyoPythonErrorException();

    // uses the python generated user report instead of the type and value strings
    virtual QString UserReport() const;

    virtual void Propagate() const;
    virtual nexException* Copy() const;

    // Accessors
    QString PickledType() const { return m_PickledType; }
    QString PickledValue() const { return m_PickledValue; }
    PyObject* GetType() const;
    PyObject* GetValue() const;

    virtual QString JournalMessage() const;
    virtual QString PythonType() const;

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();
public:

    // Messaging/Database interface
    pyoPythonErrorException(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif /* pyoPythonErrorExceptions_h */