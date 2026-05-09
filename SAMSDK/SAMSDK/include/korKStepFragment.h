/* -*- mode: c++ -*- */
#ifndef korKStepFragment_h
#define korKStepFragment_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: korKStepFragment.h
//
// Description:  Interface object for commands attached to the step.
//

// Begin local includes

#include <kprKStepFragment.h>

// Forward declarations

class kprCStep;

//bas_MEMBER_SHORTCUT_DECL(kprCStep, korC_OdbChannel, korKOdbChannelInStepShortcut);

//class korKFieldOdbChannelInStepShortcut: 
//    public korKOdbChannelInStepShortcut
//{
//  public:

//    korKFieldOdbChannelInStepShortcut(const kprKStepShortcut& s):
//	korKOdbChannelInStepShortcut(s) {}

//    virtual omuShortcutImpl* Copy() const;
//    virtual korC_OdbChannel& Get(bas_Mdb&) const;
//    virtual const korC_OdbChannel& ConstGet(const bas_Mdb&) const;
//    virtual cow_String Name() const;
//};

//class korKHistoryOdbChannelInStepShortcut: 
//    public korKOdbChannelInStepShortcut
//{
//  public:

//    korKHistoryOdbChannelInStepShortcut(const kprKStepShortcut& s):
//	korKOdbChannelInStepShortcut(s) {}

//    virtual omuShortcutImpl* Copy() const;
//    virtual korC_OdbChannel& Get(bas_Mdb&) const;
//    virtual const korC_OdbChannel& ConstGet(const bas_Mdb&) const;
//    virtual cow_String Name() const;
//};

// Class definition

class korKStepFragment: public kprKStepFragment
{
  public:

    korKStepFragment();
    korKStepFragment(const korKStepFragment&);

    virtual ~korKStepFragment();
    virtual  omuPrimitive* Copy() const;

    // Members

    omuPrimitive* GetFieldOutputStates() const;
    omuPrimitive* GetHistoryOutputStates() const;

 private:
    omuInterfaceObj::methodTable methods[1];
    omuInterfaceObj::memberTable members[3];
};

#endif  // #ifdef korKStepFragment_h
