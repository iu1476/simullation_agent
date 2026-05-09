/* -*- mode: c++ -*- */
#ifndef kprKDampingShortcut_h
#define kprKDampingShortcut_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kprKDampingShortcut.h
//
// Description:  Damping shortcuts.
//

// Includes

// Begin Local Includes

#include <basShortcut.h>
#include <kprCStep.h>
#include <kprCDirectDamping.h>
#include <kprCDirectDampingComponent.h>
#include <kprCRayleighDamping.h>
#include <kprCRayleighDampingComponent.h>
#include <kprCStructuralDamping.h>
#include <kprCStructuralDampingComponent.h>
#include <kprCCompositeDamping.h>
#include <kprCDirectDampingByFrequency.h>
#include <kprCRayleighDampingByFreq.h>
#include <kprCStructDampingByFrequency.h>

// Forward declarations

//class kprCModalDynamicsStep;
//class kprCRandomResponseStep;
class kprCResponseSpectrumStep;
//class kprCSteadyStateModalStep;

// Shortcut

basSHORTCUT_DECL(kprCDirectDamping,     kprKDirectDampingShortcut);
basSHORTCUT_DECL(kprCDirectDampingComponentList,     kprKDirectDampingComponentListShortcut);
basSHORTCUT_DECL(kprCDirectDampingComponent,     kprKDirectDampingComponentShortcut);

basMEMBER_SHORTCUT_DECL(kprCDirectDamping, kprCDirectDampingComponentList, kprKDirectDampingComponentListInDirectDampingShortcut);
basSEQUENCE_SHORTCUT_DECL(kprCDirectDampingComponentList, kprCDirectDampingComponent, kprKDirectDampingComponentInDirectDampingComponentListShortcut);


template <class Parent, class Child, int Inst>
class kprKDampingShortcut: public basShortcutImpl<Child>
{
  public:

    kprKDampingShortcut(const basShortcut<kprCStep>& p): parent(p) {}
    virtual omuShortcutImpl* Copy() const;

    virtual const Child& ConstGet(const basMdb& mdb) const;
    virtual Child& Get(basMdb& mdb) const;

    Parent &GetParent(basMdb& mdb) const
        { return parent.Get(mdb); }
    const Parent& ConstGetParent(const basMdb& mdb) const
        { return parent.ConstGet(mdb); }

    virtual QString Name() const;
    virtual QString Path() const;

    virtual bool InModel() const;
    virtual basNewModelShortcut ModelShortcut() const;

  private:

    basShortcut<Parent> parent;
};

#define KPRKDAMPING_SHORTCUT_DECL(NAME,DAMPING,PROCEDURE,ALIAS,INST) \
typedef kprKDampingShortcut<kprCStep,DAMPING,INST> ALIAS;


#define KPRKDAMPING_SHORTCUT_IMPL(NAME,DAMPING,PROCEDURE,ALIAS,INST) \
template <> DAMPING& \
kprKDampingShortcut<kprCStep,DAMPING,INST>::Get(basMdb& mdb) const \
{ \
    return dynamic_cast<PROCEDURE&>(GetParent(mdb)).NAME.Get(); \
}\
template <> const DAMPING& \
kprKDampingShortcut<kprCStep,DAMPING,INST>::ConstGet(\
    const basMdb& mdb) const\
{\
	return dynamic_cast<const PROCEDURE&>(ConstGetParent(mdb)).NAME.ConstGet();\
}\
template <> QString \
kprKDampingShortcut<kprCStep,DAMPING,INST>::Name() const\
{\
    return DAMPING::NAME ## Cmd();\
}\
template <> bool \
kprKDampingShortcut<kprCStep,DAMPING,INST>::InModel() const\
{\
     return parent.InModel();\
}\
template <> basNewModelShortcut \
kprKDampingShortcut<kprCStep,DAMPING,INST>::ModelShortcut() const\
{\
     return parent.ModelShortcut();\
}\
template class kprKDampingShortcut<kprCStep,DAMPING,INST>;

//KPRKDAMPING_SHORTCUT_DECL(directDamping,kprCDirectDamping,kprCModalDynamicsStep,kprKDirectDampingInModalDynamicsStepShortcut,1);
//KPRKDAMPING_SHORTCUT_DECL(directDamping,kprCDirectDamping,kprCRandomResponseStep,kprKDirectDampingInRandomResponseStepShortcut,2);
KPRKDAMPING_SHORTCUT_DECL(directDamping,kprCDirectDamping,kprCResponseSpectrumStep,kprKDirectDampingInResponseSpectrumStepShortcut,1);
//KPRKDAMPING_SHORTCUT_DECL(directDamping,kprCDirectDamping,kprCSteadyStateModalStep,kprKDirectDampingInSteadyStateModalStepShortcut,4);


#endif
