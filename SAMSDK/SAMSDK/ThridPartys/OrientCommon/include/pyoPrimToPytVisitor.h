/* -*- mode: c++ -*- */
#ifndef pyoPrimToPytVisitor_h
#define pyoPrimToPytVisitor_h

//
// Begin Local Includes
//
#include <Python.h>
#include <omuPrimVisitor.h>
#include <QString>
#include <omuPrimitive.h>
#include <omuDictIntPyObjectWrapper.h>
#include <omuDictStrPyObjectWrapper.h>
//#include <omu_ListPyObjectWrapper.h>
//
// Forward Declarations
//
class omuPyObjectWrapper;

//
// Class definition
//

class pyoPrimToPytVisitor :  public omuPrimVisitor
{
  public:
    // Constructors, Destructor
    pyoPrimToPytVisitor(const QString &);
    ~pyoPrimToPytVisitor();

    //
    // Visit interface
    //
    virtual void VisitPrimitve(omuPrimitive *);
    virtual void VisitPrimNumber(omuPrimNumber *);
    virtual void VisitPrimString(omuPrimString *);
    virtual void VisitPrimArray(omuPrimArray* seq);
    virtual void VisitPrimTuple(omuPrimTuple *);
    virtual void VisitPrimList(omuPrimList *);
    virtual void VisitPrimPath(omuPrimPath*);
    virtual void VisitPrimEnum(omuPrimEnumBase *);
    virtual void VisitPrimBool(omuPrimEnumBase *);
    virtual void VisitPrimBoolean(omuPrimBoolean *);
    virtual void VisitPrimNone(omuPrimNone *);
    virtual void VisitPrimType(omuPrimType*);
    virtual void VisitPrimComplex(omuPrimComplex*);
    virtual void VisitInterfaceObj(omuInterfaceObj *);
    virtual void VisitDictIntObjIntABC(omuDictIntObjIntABC*);
    virtual void VisitDictIntObjStrABC(omuDictIntObjStrABC*);
    virtual void VisitIntDict(omuPrimDictionary<int> *);
    virtual void VisitStrDict(omuPrimDictionary<QString> *);
    virtual void VisitSeqIntObj(omuSeqIntObj*);
    virtual void VisitPyObjectWrapper(omuPyObjectWrapper*);
    virtual void VisitDictIntPyObjectWrapper(omuDictPyObjectWrapper<int>*);
    virtual void VisitDictStrPyObjectWrapper(omuDictPyObjectWrapper<QString>*);
    virtual void VisitListPyObjectWrapper(omuListPyObjectWrapper*);
    //
    // Interface to fetch the result of the conversion
    //
    PyObject *GetResult() { return result;};

    //
    // Interface to convert
    //
    PyObject *Convert(omuPrimitive *prim) {
	if (prim != 0)
	    prim->Accept(this);
	else
	    Py_INCREF(Py_None);
	return result;
    };

private:

    PyObject *result;
    QString path;
};


#endif  // #ifdef pyo_PrimToPytVisitor_h
