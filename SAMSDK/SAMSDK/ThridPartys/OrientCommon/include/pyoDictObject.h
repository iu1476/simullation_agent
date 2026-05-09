/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: pyo_DictObject.h
// 
// Description:
//
//     
//

#ifndef pyoDictObject_h
#define pyoDictObject_h

//
// Includes
//
//
// Begin Local Includes
//
#include <QString>
#include <pyoCatalogObject.h>
#include <Python.h>


//
// Forward Declarations
//
template <class T> class omuDictIntObjABC;

//
// Class definition
//
template <class Key>
class pyo_DictObject : public pyoCatalogObject
{
public:
    pyo_DictObject(
	const QString &path,
	const omuDictIntObjABC<Key> &obj,
        pyoJournal* journal = 0
	);
    //
    // standard Python methods.
    //
    static void Destructor(PyObject *);                 // destructor
    // The rest are inherited from pyoCatalogObject
    
    
    //
    // Mapping (dictionary) methods
    //
    static int Contains(PyObject*, PyObject*); // Get the Number of items
    static Py_ssize_t Length(PyObject *); // Get the Number of items
    static PyObject *Subscript(PyObject *,PyObject *);  // subscript
    static int Assignment(PyObject *,PyObject *,PyObject *);  // assignment

    //
    // Type Checking interface.
    //
    static bool IsA(PyObject *);
private:
    static PySequenceMethods sequenceMethods;
    static PyMappingMethods mappingMethods;
    static PyTypeObject     typeObject;

    bool ConvertType(PyObject *,Key &,QString &); // must be specialized

};


typedef pyo_DictObject<int> pyo_DictIntObject;
typedef pyo_DictObject<QString> pyo_DictStrObject;

#endif  // #ifdef pyo_DictObject_h
