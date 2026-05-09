#ifndef pyoUtils_h
#define pyoUtils_h

#include <QString>

typedef struct _object PyObject;
void pyoInitPythonSymConst();
int pyoArrayScalarCheck(PyObject* object);
bool pyoIsSAMBooleanON(PyObject* object);
bool pyoIsSAMBooleanOFF(PyObject* object);
bool pyoIsPythonSymConst(PyObject* object);

PyObject* pyoGetSAMBoolean(bool);
PyObject* pyoGetPySymbolicConstant(const QString& key);
QString pyoGetPythonSymConstName(PyObject* object);
void pyoPrintPythonError(const char*);

#endif
