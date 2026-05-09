/*   -*- mode: c++ -*-   */
#ifndef pyoPyObjectWrapper_h
#define pyoPyObjectWrapper_h

// File Name: pyo_PyObjectWrapper.h
//
// Description:
//


//
// Includes
//

// Begin local includes
#include <Python.h>
#include <omuPrimPath.h> 
#include <omuPrimStrDictionary.h>
#include <omuPrimIntDictionary.h>
#include <omuPrimString.h>
#include <omuDictIntPyObjectWrapper.h>
#include <omuDictStrPyObjectWrapper.h>
#include <omuPyObjectWrapper.h>

//


//
// Forward Declarations.
//
class omuPrimitive;


//////// class declaration ////////
//
class pyoPyObjectWrapper : public omuPyObjectWrapper
{

public: 

    pyoPyObjectWrapper();
    pyoPyObjectWrapper(PyObject*);
    ~pyoPyObjectWrapper();


// Data Access functions
   
    PyObject *ObjectPtr() const   { return objectPtr; }
    static void InitSymbolicConstantsDictsAndTypes(void);
    static void FinalizeSymbolicConstantsDictsAndTypes(void);
    cowListString MemberList() const;
    omuPrimitive *GetMember(const char *memberName) ;
    bool IsSimpleType(PyObject* );
    omuPrimitive* ConvertNone();
    omuPrimitive* ConvertInt(PyObject* obj);
    omuPrimitive* ConvertFloat(PyObject *obj);
    omuPrimitive* ConvertString(PyObject*obj);
    omuPrimitive* ConvertList(PyObject* objList);
    omuPrimitive* ConvertRegisteredList(PyObject* objList);
    omuPrimitive* ConvertRegisteredTuple(PyObject* objList);
    omuPrimitive* ConvertRegisteredDictionary(PyObject* objList);
    omuPrimitive* ConvertTuple(PyObject* objTuple);
    omuPrimitive* ConvertDictionary(PyObject* objDict);
    omuPrimitive* ConvertInstance(PyObject* obj);
    omuPrimitive* ConvertComplex(PyObject* obj);
    omuPrimitive*  ConvertSymbolicConstantType(PyObject* obj);
    omuPrimitive* ConvertBooleanType(PyObject* obj);
    void PutInDictStrPyObjectWrapper(omuDictStrPyObjectWrapper& prim, 
		PyObject* value, PyObject* key);
    void PutInDictIntPyObjectWrapper(omuDictIntPyObjectWrapper& prim, 
		PyObject* value, PyObject* key);
    void PutInPrimIntDict(omuPrimIntDictionary& prim, 
		PyObject* value, PyObject* key);
    void PutInPrimStrDict(omuPrimStrDictionary& prim, 
		PyObject* value, PyObject* key);
    omuPrimitive *ConvertPython2omu_Primitive(PyObject* memberObj);
    void ConvertArgListToPrim(omuPrimitive& prim, PyObject *element);
    void FillDictionary(omuPrimitive& prim,PyObject * element);
    void FillPrimDictionary(omuPrimitive& prim, PyObject* element);
    void FillTuple(omuPrimTuple &tuple,PyObject* element);

    // virtuals from the base class.
    virtual QString AsString(int depth=0) const;
    virtual bool operator==(const omuPrimitive &) const;
    virtual void Accept(omuPrimVisitor *);
    virtual omuPrimitive  *Copy () const;
    virtual QString TypeString() const; // used in TypeErrorExceptions.

public:
    static PyObject* SymbolicConstantType;
    static PyObject* AbaqusBooleanType;
    static PyObject* BuiltinTypeFunction;
protected:

    PyObject        *objectPtr;

private:
    pyoPyObjectWrapper(const pyoPyObjectWrapper&);
    pyoPyObjectWrapper& operator=(const pyoPyObjectWrapper&);
};



#endif /* pyo_PyObjectWrapper_h */

