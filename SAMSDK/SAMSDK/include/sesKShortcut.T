/*   -*- mode: c++ -*-   */
#ifndef sesKShortcut_T
#define sesKShortcut_T

// Begin Local Includes
#include <sesKShortcut.h>
#include <sesKSessionState.h>
#include <omuInterfaceObj.h>
#include <omuSquareBracket.h>
#include <cowCOW.T>

template <class Child>
sesKShortcutImpl<Child>::~sesKShortcutImpl()
{
}

template <class Child>
bool sesKShortcutImpl<Child>::InModel() const
{
    return false;
}


template <class Child>
bool sesKShortcut<Child>::InModel() const
{
    return impl.ConstGet().InModel();
}


//
// Member shortcut
//
//
template <class Parent, class Child>
sesKMemberShortcut<Parent,Child>::~sesKMemberShortcut()
{ 
}

template <class Parent, class Child>
omuShortcutImpl* sesKMemberShortcut<Parent,Child>::Copy() const 
{ 
    return new sesKMemberShortcut<Parent,Child>(*this); 
}

template <class Parent, class Child>
QString sesKMemberShortcut<Parent,Child>::Path() const 
{ 
    return parent.Path() + "." + Name();
}

//
// Dictionary shortcut
//
//
template <class Parent, class Child, class Key>
sesKDictionaryShortcut<Parent,Child,Key>::~sesKDictionaryShortcut()
{ 
}

template <class Parent, class Child, class Key>
omuShortcutImpl* sesKDictionaryShortcut<Parent,Child,Key>::Copy() const 
{ 
    return new sesKDictionaryShortcut<Parent,Child,Key>(*this);
}


template <class Parent, class Child, class Key>
const Child& sesKDictionaryShortcut<Parent,Child,Key>::ConstGet(const sesKSessionState& session) const 
{
    return ConstGetParent(session).ConstGet(name);
}

template <class Parent, class Child, class Key>
Child& sesKDictionaryShortcut<Parent,Child,Key>::Get(sesKSessionState& session) const
{ 
    return GetParent(session).Get(name);
}

template <class Parent, class Child, class Key>
QString sesKDictionaryShortcut<Parent,Child,Key>::Name() const
{
    return name;
}

template <class Parent, class Child, class Key>
QString sesKDictionaryShortcut<Parent,Child,Key>::Path() const 
{
    return parent.Path() + omuSquareBracket(Name());
}

#endif