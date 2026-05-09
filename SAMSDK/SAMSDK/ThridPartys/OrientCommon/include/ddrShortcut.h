#ifndef ddrShortcut_h
#define ddrShortcut_h

// Begin local includes
#include <QString>
#include <clsIntCOW.h>
#include <clsUid.h>
#include <cowCOW.h>
#include <omuShortcut.h>

#include <typTypeTag.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;
class ddrDdb;
template <class Key, class Value> class mdlContainer;
typedef mdlContainer<QString, ddrDdb> ddrDdbContainer;

//
class ddrShortcutBaseImpl : public omuShortcutImpl
{
public:
    ddrShortcutBaseImpl() {}
    virtual ~ddrShortcutBaseImpl();

    // Return the path of the object in Python API
    virtual QString PythonPath() const;

    // Persistent name of the DDB. Empty string if not in a DDB
    virtual QString DdbName() const { return QString(); }
};


template <class Child>
class ddrShortcutImpl : public ddrShortcutBaseImpl
{
public:
    ddrShortcutImpl() {}
    virtual ~ddrShortcutImpl();
    virtual const Child& ConstGet(const ddrDdbContainer&) const = 0;
    virtual Child& Get(ddrDdbContainer&) const = 0;

    virtual omuShortcutImpl* Copy() const = 0;

    bool InModel() const { return false; }
    bool InOdb() const { return true; }
    bool InSession() const { return false; }

    // Return the name of the object, see the ddrShortcut for description
    virtual QString Name() const = 0;
    // Return the path of the object, see the ddrShortcut for description
    virtual QString Path() const = 0;

    ddrShortcutImpl(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv) { return 0; }
    static void CowDtor(clsIntCOW* cow);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    virtual typTypeTag DynTypeId() const = 0;
    static typTypeTag TypeId();

private:
};

template <class Child>
class ddrShortcut : public omuShortcutBase
{
    typedef cowCOW<ddrShortcutImpl<Child>, cowVirtual<ddrShortcutImpl<Child> > > implCOW;

public:
    ddrShortcut(const ddrShortcutImpl<Child>& implSC)
        : impl(implSC), m_ClsUid(clsUid::AllocateUid()) { }

    ddrShortcut(const implCOW& cow)
        : impl(cow), m_ClsUid(clsUid::AllocateUid()) {}

    ddrShortcut()
        : impl(0), m_ClsUid(clsUid::AllocateUid()) { }

    const Child& ConstGet(const ddrDdbContainer& ddbCont) const
    {
        return impl.ConstGet().ConstGet(ddbCont);
    }
    Child& Get(ddrDdbContainer& ddbCont) const
    {
        return impl.ConstGet().Get(ddbCont);
    }

    bool HasValue() const { return impl.HasValue(); }

    // Return the name of the object referred to by this shortcut.
    // The name is either:
    //    1. The name of the member in the parent object
    //    2. The name of the object in the repository.
    //    3. The index of the object in a sequence.
    QString Name() const { return impl.ConstGet().Name(); }

    // Return the path to the object referred to by this shortcut
    // The path is a concatenation of name of all the objects in the
    // parent-child relations that make up this shortcut.
    QString Path() const { return impl.ConstGet().Path(); }

    QString PythonPath() const { return impl.ConstGet().PythonPath(); }

    // Persistent name of the DDB. Empty string if not in a DDB
    QString DdbName() const;

    // equality. Two shortcuts are equal if they have the same path
    bool operator==(const ddrShortcut<Child>& rhs) const;

    bool operator!=(const ddrShortcut<Child>& rhs) const {
        return !operator==(rhs);
    }

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    ddrShortcut(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

    // return impl
    const implCOW& Impl() const { return impl; }

private:
    implCOW impl;

    clsUid m_ClsUid;
};


// Member

template <class Parent, class Child, int Inst>
class ddrMemberShortcut : public ddrShortcutImpl<Child>
{
public:
    virtual ~ddrMemberShortcut();

    ddrMemberShortcut(const ddrShortcut<Parent>& p) : parent(p), m_ClsUid(clsUid::AllocateUid()) {}

    virtual omuShortcutImpl* Copy() const;

    // No implementation of these supplied by the template
    // must be implemented by the instantiation.

    virtual const Child& ConstGet(const ddrDdbContainer&) const;
    virtual Child& Get(ddrDdbContainer&) const;

    Parent& GetParent(ddrDdbContainer& ddbCont) const
    {
        return parent.Get(ddbCont);
    }
    const Parent& ConstGetParent(const ddrDdbContainer& ddbCont) const
    {
        return parent.ConstGet(ddbCont);
    }

    // Return the name of the object, see the ddrShortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the ddrShortcut for description
    virtual QString Path() const;
    // Persistent name of the DDB. Empty string if not in a DDB
    virtual QString DdbName() const;

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    ddrMemberShortcut(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    ddrShortcut<Parent> parent;

    clsUid m_ClsUid;
};

// Dictionary member shortcut

template <class Parent, class Child, int Inst>
class ddrDictionaryShortcut : public ddrShortcutImpl<Child>
{
public:
    virtual ~ddrDictionaryShortcut();

    ddrDictionaryShortcut(const ddrShortcut<Parent>& p, const QString& n)
        : parent(p), name(n), m_ClsUid(clsUid::AllocateUid()) {}

    virtual omuShortcutImpl* Copy() const;

    // Possible to provide a default implementation here if cowMap is used

    virtual const Child& ConstGet(const ddrDdbContainer& ddbCont) const;
    virtual Child& Get(ddrDdbContainer& ddbCont) const;

    Parent& GetParent(ddrDdbContainer& ddbCont) const
    {
        return parent.Get(ddbCont);
    }
    const Parent& ConstGetParent(const ddrDdbContainer& ddbCont) const
    {
        return parent.ConstGet(ddbCont);
    }

    // Return the name of the object, see the ddrShortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the ddrShortcut for description
    virtual QString Path() const;
    // Persistent name of the DDB. Empty string if not in a DDB
    virtual QString DdbName() const;

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    ddrDictionaryShortcut(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    QString name;
    ddrShortcut<Parent> parent;

    clsUid m_ClsUid;
};

// Sequence member shortcut

template <class Parent, class Child, int Inst>
class ddrSequenceShortcut : public ddrShortcutImpl<Child>
{
public:
    virtual ~ddrSequenceShortcut();

    ddrSequenceShortcut(const ddrShortcut<Parent>& p, int n)
        : parent(p), index(n), m_ClsUid(clsUid::AllocateUid()) {}

    virtual omuShortcutImpl* Copy() const;

    // Possible to provide a default implementation if cowSequence is used

    virtual const Child& ConstGet(const ddrDdbContainer& ddbCont) const;
    virtual Child& Get(ddrDdbContainer& ddbCont) const;

    Parent& GetParent(ddrDdbContainer& ddbCont) const
    {
        return parent.Get(ddbCont);
    }
    const Parent& ConstGetParent(const ddrDdbContainer& ddbCont) const
    {
        return parent.ConstGet(ddbCont);
    }

    // Return the name of the object, see the ddrShortcut for description
    virtual QString Name() const;
    // Return the path of the object, see the ddrShortcut for description
    virtual QString Path() const;
    // Persistent name of the DDB. Empty string if not in a DDB
    virtual QString DdbName() const;

    // Database interface
    static void* Ctor(clsReadVisitor& rv);
    ddrSequenceShortcut(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();

private:
    int index;
    ddrShortcut<Parent> parent;

    clsUid m_ClsUid;
};

///////////////////////////////////////////////////////
// Instantiation macros.
//
//    macros are included to simplify the instantiation of these 
//    templates.
//
// Use the *_ADD macros to instantiate a shortcut that has already been 
// typedef'd.  For example, if a class had two data members that were both
// of the same object type, you would use the normal macro to instantiate
// the shortcut to the first object, and the ADD macro with the INST set 
// to 2 to instantiate the shortcut to the second object.
//
#define ddrSHORTCUT_DECL(CHILD,ALIAS) \
typedef ddrShortcut<CHILD> ALIAS;\
typedef ddrShortcutImpl<CHILD> CHILD ## IMPLSC;\
COWCOW2_DECL(CHILD ## IMPLSC,cowVirtual);\
COWCOW2_DECL(ALIAS,cowDirect);

#define ddrSHORTCUT_IMPL(CHILD,ALIAS) \
template class ddrShortcut<CHILD>;\
template class ddrShortcutImpl<CHILD>;\
COWCOW2_IMPL(CHILD ## IMPLSC,cowVirtual);\
COWCOW2_IMPL(ALIAS,cowDirect);

// For the MemberShortcut, a macro is included to hide the instantiation
// of the COW used in the implementation.
#define ddrMEMBER_SHORTCUT_DECL(PARENT,CHILD,ALIAS) \
typedef ddrMemberShortcut<PARENT,CHILD,1> ALIAS;\
ddrSHORTCUT_DECL(PARENT,PARENT ## Shortcut)

#define ddrMEMBER_SHORTCUT_DECL_ADD(PARENT,CHILD,INST,ALIAS) \
typedef ddrMemberShortcut<PARENT,CHILD,INST> ALIAS;\

#define ddrMEMBER_SHORTCUT_IMPL(PARENT,CHILD,ALIAS) \
template class ddrMemberShortcut<PARENT,CHILD,1>;

#define ddrMEMBER_SHORTCUT_IMPL_ADD(PARENT,CHILD,INST,ALIAS) \
template class ddrMemberShortcut<PARENT,CHILD,INST>;


// The dictionary shortcut also has a macro included to hide the
// instantiation of the COW used in the implementation.
#define ddrDICTIONARY_SHORTCUT_DECL(PARENT,CHILD,ALIAS) \
typedef ddrDictionaryShortcut<PARENT,CHILD,1> ALIAS; \
ddrSHORTCUT_DECL(PARENT,PARENT ## Shortcut)

#define ddrDICTIONARY_SHORTCUT_DECL_ADD(PARENT,CHILD,INST,ALIAS) \
typedef ddrDictionaryShortcut<PARENT,CHILD,INST> ALIAS;\


#define ddrDICTIONARY_SHORTCUT_IMPL(PARENT,CHILD,ALIAS) \
template class ddrDictionaryShortcut<PARENT,CHILD,1>;

#define ddrDICTIONARY_SHORTCUT_IMPL_ADD(PARENT,CHILD,INST,ALIAS) \
template class ddrDictionaryShortcut<PARENT,CHILD,INST>;

// The sequence shortcut also has a macro included to hide the
// instantiation of the COW used in the implementation.
#define ddrSEQUENCE_SHORTCUT_DECL(PARENT,CHILD,ALIAS) \
typedef ddrSequenceShortcut<PARENT,CHILD,1> ALIAS; \
ddrSHORTCUT_DECL(PARENT,PARENT ## Shortcut);

#define ddrSEQUENCE_SHORTCUT_DECL_ADD(PARENT,CHILD,INST,ALIAS) \
typedef ddrSequenceShortcut<PARENT,CHILD,INST> ALIAS; \

#define ddrSEQUENCE_SHORTCUT_IMPL(PARENT,CHILD,ALIAS) \
template class ddrSequenceShortcut<PARENT,CHILD,1>;

#define ddrSEQUENCE_SHORTCUT_IMPL_ADD(PARENT,CHILD,INST,ALIAS) \
template class ddrSequenceShortcut<PARENT,CHILD,INST>;

#endif