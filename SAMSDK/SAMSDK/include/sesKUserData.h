/* -*- mode: c++ -*- */
#ifndef sesKUserData_h
#define sesKUserData_h
//
// Includes
//

// Begin local includes
#include <Python.h>
/* todo
#include <nex_dynamicCast.h>
*/
#include <QString>
#include <typTypeTag.h>
/* todo
#include <idb_Utils.h>
*/
#include <mdlExtension.h>
#include <clsUid.h>
//
class QString;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;

//
// Class definition
//

class sesKUserData : public mdlExtension
{
public:
    //
    // Friends
    //

    //
    // Constructors, Destructor
    //
    sesKUserData();
    ~sesKUserData();

    //
    // Operators 
    //

    //
    // Member functions
    //

    mdlExtension* Copy() const;
    PyObject* SAMRepository(const QString&);

    void SetPythonObject(PyObject* rep) { m_pythonObject = rep; }

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();

    /*todo
    sesKUserData* DeepCopy() const {
        return (sesKUserData*)DDB_DeepCopyPtr(this, DynTypeId());
    }
    */


    PyObject* GetPythonObject() { return m_pythonObject; }

    //
    // Variables.  MUST be declared const since they're public
    //
    static PyObject* m_kerExtModule;

protected:


private:
    PyObject* m_pythonObject;


public:

    // Messaging/Database interface
    sesKUserData(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};

#endif  // #ifdef sesKUserData_h