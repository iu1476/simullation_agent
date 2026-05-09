/* -*- mode: c++ -*- */
#ifndef kprKDampingShortcut_T
#define kprKDampingShortcut_T

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprKDampingShortcut.T
//
// Description:  Damping shortcuts.
//

// Includes

// Begin Local Includes

#include <kprKDampingShortcut.h>

//

template <class Parent, class Child, int Inst>
omuShortcutImpl*
kprKDampingShortcut<Parent,Child,Inst>::Copy() const 
{ 
    return new kprKDampingShortcut<Parent,Child,Inst>(*this);
}

template <class Parent, class Child, int Inst>
QString
kprKDampingShortcut<Parent,Child,Inst>::Path() const 
{
    return parent.Path() + ".procedure." + Name();
}

#endif
