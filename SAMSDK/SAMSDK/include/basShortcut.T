/*  -*-    mode: c++  -*-  */
#ifndef basShortcut_T
#define basShortcut_T

///////////////////////////////////////////////////////////////////////////////
//
// File Name: bas_Shortcut.T
//
// Description:  Shortcut templates
//
// implementation of some of the members.


// Begin Local Includes
#include <basShortcut.h>
#include <omuSquareBracket.h>
#include <nexAssertException.h>
#include <nexTextException.h>
#include <nexExceptionHandling.h>
//
// Shortcut
//
template <>
basNewModelShortcut basShortcut<basNewModel>::ModelShortcut() const;
template <>
bool basShortcut<basNewModel>::InModel() const;

template <class Child>
basShortcutImpl<Child>::~basShortcutImpl()
{
}

template <class Child>
basNewModelShortcut basShortcut<Child>::ModelShortcut() const
{
    return ((basShortcutImpl<Child> &)impl.ConstGet()).ModelShortcut();
}

template <class Child>
bool basShortcut<Child>::InModel() const
{
    return impl.ConstGet().InModel();
}


#include <cowCOW.T>

//
// Member shortcut
//
//
template <class Parent, class Child, int Inst>
basMemberShortcut<Parent,Child,Inst>::~basMemberShortcut()
{ 
}

template <class Parent, class Child, int Inst>
omuShortcutImpl*
basMemberShortcut<Parent,Child,Inst>::Copy() const 
{ 
    return new basMemberShortcut<Parent,Child,Inst>(*this); 
}

template <class Parent, class Child, int Inst>
QString basMemberShortcut<Parent,Child,Inst>::Path() const 
{ 
    return parent.Path() + "." + Name();
}

template <class Parent, class Child, int Inst>
bool basMemberShortcut<Parent,Child,Inst>::InModel() const
{
    // This method is specialized in the module shortcut to return true.
    return parent.InModel();
}

template <class Parent, class Child, int Inst>
basNewModelShortcut basMemberShortcut<Parent,Child,Inst>::ModelShortcut() const
{
    // This method is specialized in the module shortcut to return 
    // the model shortcut
    return parent.ModelShortcut();
}


//
// Dictionary shortcut
//
//
template <class Parent, class Child, int Inst>
basDictionaryShortcut<Parent,Child,Inst>::~basDictionaryShortcut()
{ 
}

template <class Parent, class Child, int Inst>
omuShortcutImpl*
basDictionaryShortcut<Parent,Child,Inst>::Copy() const 
{ 
    return new basDictionaryShortcut<Parent,Child,Inst>(*this);
}


template <class Parent, class Child, int Inst>
const Child&
basDictionaryShortcut<Parent,Child,Inst>::ConstGet(const basMdb& mdb) const 
{
    const Parent &parent = ConstGetParent(mdb);
    if (!parent.IsMember(name))
        SAM_THROW(nexTextException("Error: name is not found in IsMember function"));
    return parent.ConstGet(name);
}

template <class Parent, class Child, int Inst>
Child& 
basDictionaryShortcut<Parent,Child,Inst>::Get(basMdb& mdb) const 
{ 
    Parent &parent = GetParent(mdb);

    if (!parent.IsMember(name))
        SAM_THROW(nexTextException("Error: name is not found in IsMember function"));

    return parent.Get(name);
}

template <class Parent, class Child, int Inst>
QString
basDictionaryShortcut<Parent,Child,Inst>::Name() const 
{
    return name;
}

template <class Parent, class Child, int Inst>
QString
basDictionaryShortcut<Parent,Child,Inst>::Path() const 
{
    return parent.Path() + omuSquareBracket(name);
}

template <class Parent, class Child, int Inst>
bool 
basDictionaryShortcut<Parent,Child,Inst>::InModel() const
{
    // This method is specialized in the module shortcut to return true.
    return parent.InModel();
}

template <class Parent, class Child, int Inst>
basNewModelShortcut 
basDictionaryShortcut<Parent,Child,Inst>::ModelShortcut() const
{
    // This method is specialized in the module shortcut to return 
    // the model shortcut
    return parent.ModelShortcut();
}

//
// Sequence Shortcut
//
template <class Parent, class Child, int Inst>
basSequenceShortcut<Parent,Child,Inst>::~basSequenceShortcut()
{ 
}

template <class Parent, class Child, int Inst>
omuShortcutImpl*
basSequenceShortcut<Parent,Child,Inst>::Copy() const 
{ 
    return new basSequenceShortcut<Parent,Child,Inst>(*this);
}


template <class Parent, class Child, int Inst>
const Child&
basSequenceShortcut<Parent,Child,Inst>::ConstGet(const basMdb& mdb) const 
{
    return ConstGetParent(mdb).ConstGet(index);
}

template <class Parent, class Child, int Inst>
Child& 
basSequenceShortcut<Parent,Child,Inst>::Get(basMdb& mdb) const 
{ 
    return GetParent(mdb).Get(index);
}

template <class Parent, class Child, int Inst>
QString
basSequenceShortcut<Parent,Child,Inst>::Name() const 
{
    return QString::number(index);
}

template <class Parent, class Child, int Inst>
QString basSequenceShortcut<Parent,Child,Inst>::Path() const 
{
    return parent.Path() + omuSquareBracket(index);
}

template <class Parent, class Child, int Inst>
bool basSequenceShortcut<Parent,Child,Inst>::InModel() const
{
    // This method is specialized in the module shortcut to return true.
    return parent.InModel();
}

template <class Parent, class Child, int Inst>
basNewModelShortcut basSequenceShortcut<Parent,Child,Inst>::ModelShortcut() const
{
    // This method is specialized in the module shortcut to return 
    // the model shortcut
    return parent.ModelShortcut();
}

#endif
