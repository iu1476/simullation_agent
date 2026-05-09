/* -*- mode: c++ -*- */
#ifndef basUserData_h
#define basUserData_h
// Begin local includes
#include <Python.h>
#include <QString>
#include <typTypeTag.h>
#include <mdlExtension.h>
#include <clsUid.h>

//
class basUserData;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
//
// Class definition
//

class basUserData : public mdlExtension
{
public:
    //
    // Constructors, Destructor
    //
    basUserData();
    ~basUserData();

    //
    // Member functions
    //

    mdlExtension* Copy() const;
    PyObject* SAMRepository(const QString&);
    QString SerializeUserData();
    PyObject* DesirializeUserData(const QString&);
    QString SerializeAppData();
    PyObject* VerifyMdb(PyObject*);
    PyObject* InitializeMdb();

    PyObject* DesirializeAppData(const QString&);
    void SetPythonObject(PyObject* rep) { m_pythonObject = rep; }
    QString HandlePythonException(PyObject* excType, PyObject* excValue, PyObject* traceback);
    QString ExceptionTypeStr(PyObject* excType);

    void DeserializeData(const QString& appDataStr, const QString& userDataStr);

    static void SetCallVerifyMdb(bool);
    static bool GetCallVerifyMdb();

    // Messaging/database interface

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    PyObject* GetPythonObject() { return m_pythonObject; }

    //
    // Variables.  MUST be declared const since they're public
    //
    static PyObject* m_kerExtModule;
    static PyObject* m_serializeModule;
    static PyObject* m_format_tb_Function;
    static PyObject* m_linecache_clear_Function;
protected:

private:
    PyObject* m_pythonObject;

    //disable
    basUserData(const basUserData&);
    basUserData& operator=(const basUserData&);

    static bool callVerifyMdb; //if true calls verifyMdb otherwise 
                               //it skips verifyMdb

public:

    // Messaging/Database interface
    basUserData(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);
    void NewUid();
private:

    clsUid m_ClsUid;

};

#endif  // #ifdef basUserData_h