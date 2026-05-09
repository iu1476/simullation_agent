/* -*- mode: c++ -*- */
#ifndef pyoSeqObject_h
#define pyoSeqObject_h

//
// Includes
//
//
// Begin Local Includes
//
#include <pyoCatalogObject.h>

typedef struct _object PyObject;
//
// Forward Declarations
//
class omuSeqIntObj;
//
// Class definition
//
class pyoSeqObject : public pyoCatalogObject
{
public:
    pyoSeqObject(
        const QString& path,
        const omuSeqIntObj& obj);

    virtual ~pyoSeqObject();
    //
    // standard Python methods.
    //
    static void Destructor(PyObject*);                 // destructor
    // The rest are inherited from pyoCatalogObject


    //
    // Sequence methods required by python
    //
    static Py_ssize_t Length(PyObject*); // Get the Number of items
    static PyObject* Concat(PyObject*, PyObject*);  // concat two sequences
    static PyObject* Repeat(PyObject*, Py_ssize_t);  // repeat sequence int times
    static PyObject* Item(PyObject*, Py_ssize_t);  // index operation
    static PyObject* Slice(PyObject*, Py_ssize_t, Py_ssize_t);  // slice from i-j
    static int AssignItem(PyObject*, Py_ssize_t, PyObject*);  // Item assignment
    static int AssignSlice(PyObject*, Py_ssize_t, Py_ssize_t, PyObject*);//Slice assignment

    static int Cast(pyoSeqObject*, PyObject**); //Explicit cast operation

    //
    // Type Checking interface.
    //
    static bool IsSeqObject(PyObject*);
private:
};

#endif  // #ifdef pyo_SeqObject_h