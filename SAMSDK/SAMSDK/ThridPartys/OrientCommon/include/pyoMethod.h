/* -*- mode: c++ -*- */
#ifndef pyoMethod_h
#define pyoMethod_h

//
// Includes
//

//
// Begin Local Includes
//
#include <Python.h>
#include <QString>

//
// Forward Declarations
//
class omuInterfaceObj;
class omuPrimitive;
class omuArguments;
class pyoJournal;

//
// Class definition
//

class pyoMethod : public PyObject
{

public:
    // Constructors, Destructor

    pyoMethod(PyObject *self, const QString &path, const QString &method, omuInterfaceObj*, pyoJournal*);

    virtual ~pyoMethod();

    //
    // Python interface
    //
    static void Destructor(PyObject *);                 // destructor
    static PyObject *Makecall(PyObject *, PyObject *, PyObject *);  // call
    static PyObject *Getattr(PyObject *, char *);       // getattrfunc
    static PyObject *AsString(PyObject *);              // printfunc, reprfunc

    // Used by Getattr
    static PyObject *GetDocstring(PyObject *);
    
    // used by MakeCall
    static bool dispatchMethodCallback(PyObject *self,
                                       PyObject *args,
                                       PyObject *keywords,
                                       bool isAfterCall=false,
                                       PyObject* returnValue=Py_None);

protected:

    virtual PyObject* ConvertReturnValue(QString,omuPrimitive*);

    //TSG
    //private:
    PyObject *self;             // object this method is called on
    QString path;            // this object is owned by this struct.
    QString method;          // method name
    omuInterfaceObj *abaObj;   // python object borrows this object.
                                // It is the IntObj held by the self object
    pyoJournal *journal;
};

#endif  // #ifdef pyo_Method_h
