/* -*- mode: c++ -*- */
#ifndef pytTraceback_h
#define pytTraceback_h


/*
 *   Forward declarations
 */
typedef struct _object PyObject;

void PySAMPySetLast(PyObject *exception, PyObject *value, PyObject *traceback);

void PySetLast(PyObject *exception, PyObject *value, PyObject *traceback);

#endif  /* #ifdef pyt_Traceback_h */
