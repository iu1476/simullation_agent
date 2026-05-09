#ifndef ddrShortcutPers_T
#define ddrShortcutPers_T

// Begin local includes
#include <ddrShortcut.h>
#include <clsExtQuant.h>
#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>
#include <clsClassRegistrar.h>
#include <clsClassMetadata.h>
#include <typArchCompTable.h>

template <class Child>
ddrShortcutImpl<Child>::ddrShortcutImpl(const clsReadVisitor& rv)
{
}

template <class Child>
ddrShortcut<Child>::ddrShortcut(const clsReadVisitor& rv)
    :   impl(CLS_READ_COW(rv, implCOW, ddrShortcutImpl<Child>, impl)),
        m_ClsUid(rv.GetUid())
{

}

template <class Child>
void ddrShortcutImpl<Child>::DBWrite(const clsWriteVisitor& wv) const
{
}

template <class Child>
void ddrShortcutImpl<Child>::CowDtor(clsIntCOW* cow)
{
    typedef cowCOW<ddrShortcutImpl<Child>, cowVirtual<ddrShortcutImpl<Child> > > implCOW;

    delete reinterpret_cast <implCOW*> (cow);
}

template <class Child>
void ddrShortcutImpl<Child>::InitializeMetadata(clsClassRegistrar& reg)
{
    reg.CreateClassMD(typArchCompTable::GetName(ddrShortcutImpl<Child>::TypeId()), TypeId(), 203, Ctor)
        .AddDtor(ddrShortcutImpl<Child>::CowDtor)
        .AddTableExtentQuantum(clsExtQuant::Instance().ExtentQuantumConstSmall())
        ;
}


template <class Child>
void* ddrShortcut<Child>::Ctor(clsReadVisitor& rv)
{
    return new ddrShortcut<Child>(rv);
}

template <class Child>
void ddrShortcut<Child>::CowDtor(clsIntCOW* cow)
{
    typedef cowCOW<ddrShortcut<Child>, cowDirect<ddrShortcut<Child> > > implCOW;
    delete reinterpret_cast <implCOW*> (cow);
}

template <class Child>
void ddrShortcut<Child>::DBWrite(const clsWriteVisitor& wv) const
{
    CLS_WRITE_CHECK(wv);
    CLS_WRITE_COW(wv, impl);
}

template <class Child>
void ddrShortcut<Child>::InitializeMetadata(clsClassRegistrar& reg)
{
    reg.CreateClassMD(typArchCompTable::GetName(ddrShortcut<Child>::TypeId()),
        TypeId(), 203, Ctor)
        .AddDtor(ddrShortcut<Child>::CowDtor)
        .AddTableExtentQuantum(clsExtQuant::Instance().ExtentQuantumConstSmall())
        .CLS_ATTR_COW(impl, ddrShortcutImpl<Child>)
        ;
}

template <class Parent, class Child, int Inst>
ddrMemberShortcut<Parent, Child, Inst>::ddrMemberShortcut(const clsReadVisitor& rv)
    : //ddrShortcutImpl<Child>(CLS_READ_BASE(rv)),
    parent(CLS_READ_OBJ(rv, parent)),
    m_ClsUid(rv.GetUid())
{}

template <class Parent, class Child, int Inst>
void*
ddrMemberShortcut<Parent, Child, Inst>::Ctor(clsReadVisitor& rv)
{
    return new ddrMemberShortcut<Parent, Child, Inst>(rv);
}


template <class Parent, class Child, int Inst>
void
ddrMemberShortcut<Parent, Child, Inst>::DBWrite(const clsWriteVisitor& wv) const
{
    CLS_WRITE_CHECK(wv);
    //CLS_WRITE_BASE(wv, ddrShortcutImpl<Child>);
    CLS_WRITE_OBJ(wv, parent, parent);
}

template <class Parent, class Child, int Inst>
void
ddrMemberShortcut<Parent, Child, Inst>::InitializeMetadata(clsClassRegistrar& reg)
{
    reg.CreateClassMD(typArchCompTable::GetName(ddrMemberShortcut<Parent, Child, Inst>::TypeId()), TypeId(), 203, Ctor, ddrShortcutImpl<Child>::TypeId())
        .CLS_ATTR_OBJ(parent, ddrShortcut<Parent>)
        .AddDtor(ddrMemberShortcut<Parent, Child, Inst>::CowDtor)
        .AddTableExtentQuantum(clsExtQuant::Instance().ExtentQuantumConstMedium())
        ;
}

template <class Parent, class Child, int Inst>
ddrDictionaryShortcut<Parent, Child, Inst>::ddrDictionaryShortcut(const clsReadVisitor& rv)
    : //ddrShortcutImpl<Child>(CLS_READ_BASE(rv)),
    name(CLS_READ_STRING(rv, name)),
    parent(CLS_READ_OBJ(rv, parent)),
    m_ClsUid(rv.GetUid())
{

}

template <class Parent, class Child, int Inst>
void* ddrDictionaryShortcut<Parent, Child, Inst>::Ctor(clsReadVisitor& rv)
{
    return new ddrDictionaryShortcut<Parent, Child, Inst>(rv);
}


template <class Parent, class Child, int Inst>
void
ddrDictionaryShortcut<Parent, Child, Inst>::DBWrite(const clsWriteVisitor& wv) const
{
    CLS_WRITE_CHECK(wv);
    //CLS_WRITE_BASE(wv, ddrShortcutImpl<Child>);
    CLS_WRITE_PRIM(wv, name);
    CLS_WRITE_OBJ(wv, parent, parent);
}

template <class Parent, class Child, int Inst>
void ddrDictionaryShortcut<Parent, Child, Inst>::InitializeMetadata(clsClassRegistrar& reg)
{
    reg.CreateClassMD(typArchCompTable::GetName(ddrDictionaryShortcut<Parent, Child, Inst>::TypeId()), TypeId(), 203, Ctor, ddrShortcutImpl<Child>::TypeId())
        .CLS_ATTR_STRING(name)
        .CLS_ATTR_OBJ(parent, ddrShortcut<Parent>)
        .AddDtor(ddrDictionaryShortcut<Parent, Child, Inst>::CowDtor)
        .AddTableExtentQuantum(clsExtQuant::Instance().ExtentQuantumConstSmall())
        ;
}

template <class Parent, class Child, int Inst>
void* ddrSequenceShortcut<Parent, Child, Inst>::Ctor(clsReadVisitor& rv)
{
    return new ddrSequenceShortcut<Parent, Child, Inst>(rv);
}

template <class Parent, class Child, int Inst>
ddrSequenceShortcut<Parent, Child, Inst>::ddrSequenceShortcut(const clsReadVisitor& rv)
    : //ddrShortcutImpl<Child>(CLS_READ_BASE(rv)),
    index(CLS_READ_PRIM(rv, int, index)),
    parent(CLS_READ_OBJ(rv, parent)),
    m_ClsUid(rv.GetUid())
{

}

template <class Parent, class Child, int Inst>
void ddrSequenceShortcut<Parent, Child, Inst>::DBWrite(const clsWriteVisitor& wv) const
{
    CLS_WRITE_CHECK(wv);
    //CLS_WRITE_BASE(wv, ddrShortcutImpl<Child>);
    CLS_WRITE_PRIM(wv, index);
    CLS_WRITE_OBJ(wv, parent, parent);
}

template <class Parent, class Child, int Inst>
void ddrSequenceShortcut<Parent, Child, Inst>::InitializeMetadata(clsClassRegistrar& reg)
{
    reg.CreateClassMD(typArchCompTable::GetName(ddrSequenceShortcut<Parent, Child, Inst>::TypeId()), TypeId(), 203, Ctor, ddrShortcutImpl<Child>::TypeId())
        .CLS_ATTR_INT(index)
        .CLS_ATTR_OBJ(parent, ddrShortcut<Parent>)
        .AddDtor(ddrSequenceShortcut<Parent, Child, Inst>::CowDtor)
        .AddTableExtentQuantum(clsExtQuant::Instance().ExtentQuantumConstMedium());
}

#endif