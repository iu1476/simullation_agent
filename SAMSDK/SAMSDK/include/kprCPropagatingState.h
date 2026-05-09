/*   -*- mode: c++ -*-   */
#ifndef kprCPropagatingState_h
#define kprCPropagatingState_h

// Includes

// Begin local includes

#include <cowCOW.h>
#include <mdlPropagationStatus.h>
#include <clsxoList.h>
#include <kprCStep.h>
#include <typTypeTag.h>

// Forward declarations

class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

#include <clsUid.h>

// Class to hold step-name, status, state and procedure-cow

template <class State>
struct kprCPropagatingState
{
    typedef cowArrayCOW<State, cowVirtual<State> > StateCOW;
    kprCPropagatingState();

    // Messaging/database interface
    virtual typTypeTag DynTypeId() const;

    static typTypeTag TypeId();

    static void* Ctor(clsReadVisitor& rv);
    static void Dtor(clsIntCOW* cow);
    kprCPropagatingState(const clsReadVisitor& rv);
    virtual void DBWrite(const clsWriteVisitor& wv) const;
    static void InitializeMetadata(clsClassRegistrar& reg);

    // Data members

    QString stepName; // 8, 1; 16, 2
    mdlPropagationStatusEnm status; // 24, 6
    cowArrayCOW<State, cowVirtual<State> > state; // 32, 4; 40, 5
    kprCStepCOW procedure; // 48

private:
    clsUid m_ClsUid; // 64
};

// Macros
#define KPRCPROPAGATING_STATE_DECL(TYPE,NAME) \
typedef kprCPropagatingState<TYPE> NAME;\
CLSxoLIST_ITER_DECL(NAME, NAME ## List);\
COWCOW2_DECL(NAME,cowDirect);

#define KPRCPROPAGATING_STATE_IMPL(TYPE,NAME) \
template <> typTypeTag \
kprCPropagatingState<TYPE>::TypeId()\
{\
    return TYP_TIX_ ## NAME;\
}\
CLSxoLIST_ITER_IMPL(NAME, NAME ## List);        \
template class kprCPropagatingState<TYPE>;    \
COWCOW2_IMPL(NAME,cowDirect);

#define KPRC_PROPAGATING_STATE_TT(NAME) \
    {\
        typ_Phase0TT,\
        typNONE,\
        #NAME\
    },

#endif /* kprC_PropagatingState_h */
