/* -*- mode: c++ -*- */
#ifndef pyoCatalogObject_h
#define pyoCatalogObject_h

//
// Includes
//

//
// Begin Local Includes
//


#include <Python.h>
#include <QString>
#include <pyoJournal.h>

//
// Forward Declarations
//

class omuArguments;
class omuInterfaceObj;
class omuPrimitive;
class omuPrimTuple;
//
// Class definition
//


//
// Define a C++ object for the type.
//
class pyoCatalogObject : public PyObject
{
public:
    pyoCatalogObject(const QString &path, const omuInterfaceObj &obj, pyoJournal* recoverFile = 0);
    virtual ~pyoCatalogObject();

    void IncRef();
    void DecRef();

    //
    // standard Python methods.
    //
    static void Destructor(PyObject *);                 // destructor
    
    // returns new reference
    static PyObject *Repr(PyObject *);	                // reprfunc
    // returns new reference
    static PyObject *AsString(PyObject *);	        // AsString
    // returns new reference or NULL
    static PyObject *Getattr(PyObject *, char *);       // getattrfunc
    static PyObject *Getattro(PyObject *, PyObject *);  // getattrofunc
    
    static int Setattr(PyObject *, char *, PyObject *); // setattrfunc
    static int Setattro(PyObject *, PyObject *, PyObject *); // setattrofunc
    static PyObject* RichCompare(PyObject *, PyObject *, int);// richcmpfunc
    static int Compare(PyObject *, PyObject *);	        // cmpfunc
    
    static PyObject *New(PyTypeObject *tp);	// newfunc

    //
    // standard Python Number methods.
    static PyObject *AddOperation(PyObject *, PyObject *);
    static PyObject *SubOperation(PyObject *, PyObject *);
    static PyObject *MulOperation(PyObject *, PyObject *);
    static PyObject *DivOperation(PyObject *, PyObject *);
    static PyObject *UnaryNegative(PyObject *);
    static PyObject *Absolute(PyObject *);

    //
    // helping methods
    //    
    static int Coerce(PyObject **, PyObject **);
    static int Nonzero(PyObject *);

    static PyObject *UnaryUndef(PyObject *);
    static PyObject *BinUndef(PyObject *, PyObject *);
    static PyObject *TerUndef(PyObject *, PyObject *, PyObject *);

    //
    // The Python Type object definition
    //
    static PyTypeObject Type;

    // Type Checking interface.
    //
    static bool IsCatalogObject(PyObject *);

    //
    // get data
    // 
    omuInterfaceObj *GetInterfaceObject() { return abaObj;}

    // methods used to convert Python args to omu
    // the QString argument should not be by reference.
    static omuArguments *ConvertArgListToPrim(PyObject *, QString);
    static void PutPythonObject(omuPrimTuple &,PyObject *, int argIndex, QString);
    static void FillDictionary(PyObject *, omuPrimitive &, QString);
    static void FillTuple(PyObject *, omuPrimTuple &, QString);

    // convert omu primitive to Python (using visitor)
    static PyObject *ConvertToPython(const QString& path, omuPrimitive *, pyoJournal*);
    // implement weak reference
    bool IsStale();
    void SetStale(bool value);
    bool RaiseIfStale(QString path="");

    // custom Kernel
    static void SetCustomKernelLoaded();
    bool HasCustomData();
    int GetCustomDataStatus();
    void SetCustomDataStatus(int);
    QString GetTypesAllowedAsString();

protected:
    
    QString calculated_path; // 16, 2;24,3
    omuInterfaceObj *abaObj;  // python object owns this int obj.// 32, 4
    pyoJournal* recoverFile;  // This is borrowed, 40, 5

    friend class pyoCatalogRegistry; // for Path & Compare
    QString Path();
    int ComparePath(const QString&);

private:
    QString path;

private:
    static bool customKernelLoaded;
    int customDataStatus;

    static PyObject* m_localModule;
    static PyObject* m_localDict;
    static PyObject* m_localTypes;

};

#endif  // #ifdef pyo_CatalogObject_h


