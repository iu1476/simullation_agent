#ifndef omuPrimVisitor_h
#define omuPrimVisitor_h

//
// Forward Declarations
//
class omuPrimNumber;
class omuPrimString;
class omuPrimArray;
class omuPrimTuple;
class omuPrimList;
class omuPrimitive;
class omuPrimPath;
class omuPrimEnumBase;
class omuPrimBoolean;
class omuPrimNone;
class omuPrimType;
class omuPrimComplex;
class omuInterfaceObj;
class omuSeqIntObj;
class QString;
class omuPyObjectWrapper;
class omuListPyObjectWrapper;

template <class T> class omuDictIntObjABC;
typedef omuDictIntObjABC<int> omuDictIntObjIntABC;
typedef omuDictIntObjABC<QString> omuDictIntObjStrABC;

template <class T> class omuPrimDictionary;
template <class T> class omuDictPyObjectWrapper;

//
// Class definition
//

class omuPrimVisitor
{
public:
    //
    // Visit interface
    //
    virtual void VisitPrimitve(omuPrimitive*) = 0;
    virtual void VisitPrimNumber(omuPrimNumber*) = 0;
    virtual void VisitPrimString(omuPrimString*) = 0;
    virtual void VisitPrimArray(omuPrimArray* seq) = 0;
    virtual void VisitPrimTuple(omuPrimTuple*) = 0;
    virtual void VisitPrimList(omuPrimList*) = 0;
    virtual void VisitPrimPath(omuPrimPath*) = 0;
    virtual void VisitPrimEnum(omuPrimEnumBase*) = 0;
    virtual void VisitPrimBool(omuPrimEnumBase*) = 0;
    virtual void VisitPrimBoolean(omuPrimBoolean*) = 0;
    virtual void VisitPrimNone(omuPrimNone*) = 0;
    virtual void VisitPrimType(omuPrimType*) = 0;
    virtual void VisitPrimComplex(omuPrimComplex*) = 0;
    virtual void VisitInterfaceObj(omuInterfaceObj*) = 0;
    virtual void VisitDictIntObjIntABC(omuDictIntObjIntABC*) = 0;
    virtual void VisitDictIntObjStrABC(omuDictIntObjStrABC*) = 0;
    virtual void VisitIntDict(omuPrimDictionary<int>*) = 0;
    virtual void VisitStrDict(omuPrimDictionary<QString>*) = 0;
    virtual void VisitSeqIntObj(omuSeqIntObj*) = 0;
    virtual void VisitPyObjectWrapper(omuPyObjectWrapper*) = 0;
    virtual void VisitDictIntPyObjectWrapper(omuDictPyObjectWrapper<int>*) = 0;
    virtual void VisitDictStrPyObjectWrapper(omuDictPyObjectWrapper<QString>*) = 0;
    virtual void VisitListPyObjectWrapper(omuListPyObjectWrapper*) = 0;
protected:

    // Constructors is protected, so that this class cannot be instantiated
    omuPrimVisitor() { };
};

#endif // !omu_PrimVisitor_h
