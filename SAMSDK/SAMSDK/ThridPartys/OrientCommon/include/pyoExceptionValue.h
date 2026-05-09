/* -*- mode: c++ -*- */
#ifndef pyoExceptionValue_h
#define pyoExceptionValue_h

//
// Includes
//

//
// Begin Local Includes
//
#include <Python.h>
#include <QString>
#include <nexException.h>
//
// Forward Declarations
//


//
// Class definition
//

class pyoExceptionValue : public PyObject
{
public:
    // Constructors, Destructor
    pyoExceptionValue(const nexException&);

    const nexException& Exception() const { return samExc.ConstGet(); }

    //
    // Python interface
    //
    static void Destructor(PyObject*);         // destructor
    static PyObject* AsString(PyObject*);	// strfunc

    static bool IsException(const PyObject*);

private:
    nexExceptionCOW samExc;    // the abaqus exception.
};

#endif  // #ifdef pyoExceptionValue_h