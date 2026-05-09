/*   -*- mode: c++ -*-   */
#ifndef ddrShortcut_T
#define ddrShortcut_T

///////////////////////////////////////////////////////////////////////////////
//
// File Name: ddrShortcut.T
//
// Description:  Shortcut templates
//
// implementation of some of the members.

#include <stdio.h>

// Begin Local Includes
#include <ddrShortcut.h>
#include <ddrDdbContainer.h>
#include <nexExceptionHandling.h>
#include <omuAccessErrorException.h>

//
// Shortcut
//
template <class Child>
QString ddrShortcut<Child>::DdbName() const
{
    return impl.ConstGet().DdbName();
}

template <class Child>
bool ddrShortcut<Child>::operator==(const ddrShortcut<Child>& rhs) const
{
    QString path;
    QString rhsPath;

    if (HasValue())
        path = Path();

    if (rhs.HasValue())
        rhsPath = rhs.Path();

    return (path == rhsPath);
}

template <class Child>
ddrShortcutImpl<Child>::~ddrShortcutImpl()
{}

//
// Member shortcut
//
//
template <class Parent, class Child, int Inst>
ddrMemberShortcut<Parent, Child, Inst>::~ddrMemberShortcut()
{

}

#include <cowCOW.T>

template <class Parent, class Child, int Inst>
omuShortcutImpl* ddrMemberShortcut<Parent, Child, Inst>::Copy() const
{
    return new ddrMemberShortcut<Parent, Child, Inst>(*this);
}

template <class Parent, class Child, int Inst>
QString ddrMemberShortcut<Parent, Child, Inst>::Path() const
{
    return parent.Path() + "." + Name();
}

template <class Parent, class Child, int Inst>
QString ddrMemberShortcut<Parent, Child, Inst>::DdbName() const
{
    // This method is specialized in the module shortcut to return true.
    return parent.DdbName();
}


//
// Dictionary shortcut
//
//
template <class Parent, class Child, int Inst>
ddrDictionaryShortcut<Parent, Child, Inst>::~ddrDictionaryShortcut()
{

}

template <class Parent, class Child, int Inst>
omuShortcutImpl* ddrDictionaryShortcut<Parent, Child, Inst>::Copy() const
{
    return new ddrDictionaryShortcut<Parent, Child, Inst>(*this);
}


template <class Parent, class Child, int Inst>
const Child& ddrDictionaryShortcut<Parent, Child, Inst>::ConstGet(const ddrDdbContainer& ddbCont) const
{
    const Parent& parent = ConstGetParent(ddbCont);

    if (!parent.IsMember(name))
        SAM_THROW(omuAccessErrorException(name));

    return parent.ConstGet(name);
}

template <class Parent, class Child, int Inst>
Child& ddrDictionaryShortcut<Parent, Child, Inst>::Get(ddrDdbContainer& ddbCont) const
{
    Parent& parent = GetParent(ddbCont);

    if (!parent.IsMember(name))
        SAM_THROW(omuAccessErrorException(name));

    return parent.Get(name);

}

template <class Parent, class Child, int Inst>
QString ddrDictionaryShortcut<Parent, Child, Inst>::Name() const
{
    return name;
}

template <class Parent, class Child, int Inst>
QString ddrDictionaryShortcut<Parent, Child, Inst>::Path() const
{
    return parent.Path() + "['" + name + "']";
}

template <class Parent, class Child, int Inst>
QString ddrDictionaryShortcut<Parent, Child, Inst>::DdbName() const
{
    // This method is specialized in the module shortcut to return true.
    return parent.DdbName();
}


//
// Sequence Shortcut
//
template <class Parent, class Child, int Inst>
ddrSequenceShortcut<Parent, Child, Inst>::~ddrSequenceShortcut()
{
}

template <class Parent, class Child, int Inst>
omuShortcutImpl* ddrSequenceShortcut<Parent, Child, Inst>::Copy() const
{
    return new ddrSequenceShortcut<Parent, Child, Inst>(*this);
}

template <class Parent, class Child, int Inst>
const Child& ddrSequenceShortcut<Parent, Child, Inst>::ConstGet(const ddrDdbContainer& ddbCont) const
{
    return ConstGetParent(ddbCont).ConstGet(index);
}

template <class Parent, class Child, int Inst>
Child& ddrSequenceShortcut<Parent, Child, Inst>::Get(ddrDdbContainer& ddbCont) const
{
    return GetParent(ddbCont).Get(index);
}

template <class Parent, class Child, int Inst>
QString ddrSequenceShortcut<Parent, Child, Inst>::Name() const
{
    return QString::number(index);
}

template <class Parent, class Child, int Inst>
QString ddrSequenceShortcut<Parent, Child, Inst>::Path() const
{
    return parent.Path() + "[" + QString::number(index) + "]";
}

template <class Parent, class Child, int Inst>
QString ddrSequenceShortcut<Parent, Child, Inst>::DdbName() const
{
    // This method is specialized in the module shortcut to return true.
    return parent.DdbName();
}

#endif