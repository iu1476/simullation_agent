/*   -*- mode: c++ -*-   */
#ifndef mdlPropagatingAttribute_h
#define mdlPropagatingAttribute_h

// Includes

// Begin local includes
#include <cowCOW.h>
#include <QString>

#include <clsxpListInt.h>
#include <clsxpListString.h>
#include <clsxp1DArrayInt.h>
#include <clsxp1DArrayListFloat.h>
#include <clsUid.h>

#include <typTypeTag.h>
#include <omiComplex.h>
#include <mdlPropAttributeState.h>


// Forward declarations

class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;


// Class definition

template <class Value>
class mdlPropAttr
{
public:

    mdlPropAttr();
    mdlPropAttr(const Value&);
    ~mdlPropAttr();

    mdlPropAttr<Value>& operator=(const Value&);
    mdlPropAttr<Value>& operator=(
        const mdlPropAttributeStateEnm&);

    bool operator==(const mdlPropAttr<Value>&) const;
    bool operator!=(const mdlPropAttr<Value>&) const;
    bool operator==(const Value&) const;
    bool operator!=(const Value&) const;
    bool operator==(mdlPropAttributeStateEnm) const;
    bool operator!=(mdlPropAttributeStateEnm) const;

    // Interface

    void Zero();                // Zero current value
    void Propagate();           // Propagate current state
    void Modify(const mdlPropAttr<Value>&);
    void SetStatus(const char* attName,
        const mdlPropAttributeStateConst& setting,
        bool beingCreated);

    // WARNING:  ForceState SHOULD ALMOST NEVER BE USED.  The client
    // should rely on the Propagate(), Modify() and other methods 
    // for proper behavior.  The ForceState() interface is only 
    // provided as a means to build a propagating attribute 
    // from scratch in special situations
    void ForceState(mdlPropAttributeStateEnm);

    // Query

    Value& Get();                 // Get non-const ref to current value
    const Value& ConstGet() const;// Get const ref to current value
    bool IsModified() const;
    bool IsConditionModified() const;
    bool IsActive() const;
    bool IsFree() const;
    mdlPropAttributeStateEnm State() const { return state; }

    // Messaging/database interface
    typTypeTag DynTypeId() const;

    static typTypeTag TypeId();

    mdlPropAttr(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void NewUid();

protected:

    // Data members

    Value val;
    mdlPropAttributeStateEnm state;

private:
    clsUid m_ClsUid;
};


// Help with typetable entries
// stream operators for class mdlPropAttr
//
// We need to explicitely instantiate the TypeId method before it is used
//
#define MDLPROP_ATTR_DECL(TYPE,NAME) \
typedef mdlPropAttr<TYPE> NAME;\
COWCOW2_DECL(NAME,cowDirect);


#define MDL_PROP_ATTR_TT(NAME) \
    {\
        typ_Phase0TT,\
        typNONE,\
        #NAME\
    },
// Some useful pre-instantiations

MDLPROP_ATTR_DECL(QString, mdlPropString);
MDLPROP_ATTR_DECL(double, mdlPropDouble);
MDLPROP_ATTR_DECL(bool, mdlPropBool);
MDLPROP_ATTR_DECL(clsxpListInt, mdlPropListInt);
MDLPROP_ATTR_DECL(int, mdlPropInt);
MDLPROP_ATTR_DECL(clsxp1DArrayInt, mdlProp1DArrayInt);
MDLPROP_ATTR_DECL(clsxpListString, mdlPropListString);
MDLPROP_ATTR_DECL(clsxp1DArrayListFloat, mdlProp1DArrayListFloat);


#define MDLPROP_ATTR_IMPL(TYPE,NAME) \
template <> typTypeTag \
mdlPropAttr<TYPE>::TypeId()\
{\
    return TYP_TIX_ ## NAME;\
}\
template class mdlPropAttr<TYPE>;\
COWCOW2_IMPL(NAME,cowDirect);
#endif /* mdlPropagatingAttribute_h */
