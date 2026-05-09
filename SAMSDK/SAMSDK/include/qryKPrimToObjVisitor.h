/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: qryKPrimToObjVisitor.h
// 
// Description:
//
//    This is an immplimentation of the visitor pattern.  It works on 
//    an omu primitive and by walking down an mdl_SyM path it converts the
//    primitive into an object pointer  
//


#ifndef qryKPrimToObjVisitor_h
#define qryKPrimToObjVisitor_h

//
// Begin Local Includes
//
#include <cowBtree.h>
#include <cowListString.h>
#include <omuArguments.h>
#include <omuPrimVisitor.h>
#include <omuPrimitive.h>
#include <omuPyObjectWrapper.h>
#include <omuDictIntPyObjectWrapper.h>
#include <omuDictStrPyObjectWrapper.h>
#include <omuListPyObjectWrapper.h>

//
// Forward Declarations
//
//
// Class definition
//

class qryKPrimToObjVisitor : public omuPrimVisitor
{
public:
    // Constructors, Destructor
    qryKPrimToObjVisitor(cowListString _path);
    qryKPrimToObjVisitor(cowListString _path, const QString& method, const omuArguments& mArgs);
    ~qryKPrimToObjVisitor();

    //
    // Visit interface
    //
    virtual void VisitPrimitve(omuPrimitive*);
    virtual void VisitPrimNumber(omuPrimNumber*);
    virtual void VisitPrimString(omuPrimString*);
    virtual void VisitPrimArray(omuPrimArray*);
    virtual void VisitPrimTuple(omuPrimTuple*);
    virtual void VisitPrimList(omuPrimList*);
    virtual void VisitPrimPath(omuPrimPath*);
    virtual void VisitPrimEnum(omuPrimEnumBase*);
    virtual void VisitPrimBool(omuPrimEnumBase*);
    virtual void VisitPrimBoolean(omuPrimBoolean*);
    virtual void VisitPrimNone(omuPrimNone*);
    virtual void VisitPrimType(omuPrimType*);
    virtual void VisitPrimComplex(omuPrimComplex*);
    virtual void VisitInterfaceObj(omuInterfaceObj*);
    virtual void VisitPyObjectWrapper(omuPyObjectWrapper*);
    virtual void VisitDictIntPyObjectWrapper(omuDictIntPyObjectWrapper*);
    virtual void VisitDictStrPyObjectWrapper(omuDictStrPyObjectWrapper*);
    virtual void VisitDictIntObjIntABC(omuDictIntObjIntABC*);
    virtual void VisitDictIntObjStrABC(omuDictIntObjStrABC*);
    virtual void VisitDictIntObjEnumABC(omuDictIntObjEnumABC*);
    virtual void VisitIntDict(omuPrimDictionary<int>*);
    virtual void VisitStrDict(omuPrimDictionary<QString>*);
    virtual void VisitSeqIntObj(omuSeqIntObj*);
    virtual void VisitListPyObjectWrapper(omuListPyObjectWrapper*);

    //
    // Interface to fetch the result of the conversion
    //
    omuPrimitive* GetPrimResult() { return primResult; };

    bool didDeltaQuery() const { return deltaWasDone; }
    void setDeltaProcessing(bool doDQ = true) { doDeltaQuery = doDQ; }

    omuPrimitive* ConvertToPrim(omuPrimitive* prim) 
    {
        if (prim != 0)
            prim->Accept(this);
        return primResult;
    };

    bool summaryIsChanged() const { return summaryChanged; }
    void removePath();

    //  called by qryKfinalize to delete static data
    static void Finalize();

private:

    omuPrimitive* primResult; // 8, 1
    cowListString path; // 16
    cowListString orig_path; // 48
    QString pathAsString; // 80, 10; 88, 11
    bool summaryChanged; // 96,
    bool deltaWasDone; // 97
    bool doDeltaQuery; // 98
    QString methodName; // 104, 13; 112, 14
    omuArguments methodArgs; // 120
};


#endif  // #ifdef qryKPrimToObjVisitor_h