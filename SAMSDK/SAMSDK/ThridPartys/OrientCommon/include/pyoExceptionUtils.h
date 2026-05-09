////////////////////////////////////////////////////////////////////
//
//  pyo_ExceptionUtils
//
//  utilities to print python traceback and error
//
#ifndef pyoExceptionUtils_h
#define pyoExceptionUtils_h

// Begin Local Includes
#include <QString>
#include <Python.h>

void pyoPrintPythonError(QString msg = "", PyObject* exc_type = NULL, PyObject* exc_value = NULL, PyObject* exc_tb = NULL);

QString pyoFormatPythonError(bool includeTraceback = true, bool printError = false, QString msg = "");

#endif // pyo_ExceptionUtils_h
