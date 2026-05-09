/* -*- mode: c++ -*- */
#ifndef pyoExceptionBinding_h
#define pyoExceptionBinding_h

// Includes

// Begin local includes
#include <QString>

#include <cowMap.h>
#include <typTypeTag.h>
#include <nexException.h>
#include <omiSingleton.h>

typedef struct _object PyObject;
typedef PyObject* PyObjectP;
COWMAP_ITER_DECL(typTypeTag, PyObjectP, pyoExceptionMap);

class pyoExceptionBinding : public omiSingleton<pyoExceptionBinding>
{
    friend class omiSingleton<pyoExceptionBinding>;
    pyoExceptionBinding();

public:
    ~pyoExceptionBinding();
    // 
    // register a mapping between a python object, which is the python
    // exception type to the type tag of the Abaqus excpetion type.
    // 
    void Register(PyObject*, typTypeTag);

    //
    // SetPython Error will set the error state for python based on an
    // excpetion. It is the caller's responsibility to catch the exceptions,
    // and then return the proper error code to python so that it will 
    // raise the error (sometimes this is NULL pointer, sometimes it is the
    // integer 1.)
    //
    void SetPythonError(const nexException&);

    // Set the python error appending the traceback to the error value string
    // Note:  This will change the value type but not the error type
    void SetPythonErrorWithTrace(const nexException&, const char* auxTrace);
    //
    // SetPythonMemoryError will set the error state for memory errors.
    // It is the caller's responsibility catch the exceptions,
    // and then return the proper error code to python so that it will 
    // raise the error (sometimes this is NULL pointer, sometimes it is the
    // integer 1.)
    //
    void SetPythonMemoryError();

    //
    // Throw Abaqus Error, This function will throw the correct 
    // exception based on the Python exception passed in. This function
    // will never return, it will always throw an exception.
    //
    void ThrowSAMException(PyObject* type, PyObject* value,
        PyObject* traceback = NULL);

    //
    // These return Abaqus specific Python exception objects.
    //
    PyObject* ExceptionRaised() const;
    PyObject* ShutdownCalled() const;

private:
    PyObject* samException;
    PyObject* samExceptionType;
    PyObject* shutdownCalled;
    pyoExceptionMap map;
};

#endif