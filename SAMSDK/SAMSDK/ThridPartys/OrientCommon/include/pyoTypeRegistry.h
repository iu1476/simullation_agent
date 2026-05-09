/* -*- mode: c++ -*- */
#ifndef pyoTypeRegistry_h
#define pyoTypeRegistry_h
//
// Includes
//

//
// Begin Local Includes
//
#include <omiSingleton.h>
#include <QString>

#include <pyoSeqObject.h>
#include <pyoDictObject.h>
#include <pyoTypeRegistryPtr.h>

class pyoTypeRegistry : public omiSingleton<pyoTypeRegistry> 
{
    friend class omiSingleton<pyoTypeRegistry>;
    pyoTypeRegistry();

    // the registry is a singleton
    // omu_TypeRegistryCache::Instance()
    omuTypeRegistryCache &typeObjectCache;

    // Name must start with a Capital letter or underscore and
    // only contain letters, digits and underscores.
    bool ValidNameCheck(const QString&);
    
public:

    ~pyoTypeRegistry();

    // Add a type object to the registry
    bool RegisterType(const QString& typeName);

    bool FillInType(pyoCatalogObject *pObj);

    PyTypeObject *GetTypeObject(const QString& typeName) const;


    //
    // standard Python methods.
    //
    static PyObject *Repr(PyObject *);	                // reprfunc
    static PyObject *Getattr(PyObject *, char *);       // getattrfunc
    static PyObject *Getattro(PyObject *, PyObject *);  // getattrofunc

    //
    // The Python Type object definition
    // used as base for all Python types in the registry
    //
    static PyTypeObject Type;
};

#endif