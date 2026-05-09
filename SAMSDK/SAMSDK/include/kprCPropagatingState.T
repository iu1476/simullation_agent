#ifndef kprCPropagatingState_T
#define kprCPropagatingState_T

#include <kprCPropagatingState.h>
#include <cowCOW.T>
#include <clsxoList.T>

#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>
#include <clsClassRegistrar.h>
#include <clsTypeAdapter.h>

template <class State>
kprCPropagatingState<State>::kprCPropagatingState()
	:	stepName(""), status(mdl_NOT_YET_ACTIVE), 
		state(0), procedure(0), m_ClsUid(clsUid::AllocateUid())
{

}

template <class State>
typTypeTag kprCPropagatingState<State>::DynTypeId() const
{
	return TypeId();
}

template <class State>
void* kprCPropagatingState<State>::Ctor(clsReadVisitor& rv)
{
	return new kprCPropagatingState<State>(rv);
}

template <class State>
void kprCPropagatingState<State>::Dtor(clsIntCOW* cow)
{
	if (cow)
		delete reinterpret_cast<cowCOW< kprCPropagatingState<State>, cowDirect< kprCPropagatingState<State> > >*>(cow);
}

template <class State>
kprCPropagatingState<State>::kprCPropagatingState(const clsReadVisitor& rv)
	:	stepName(CLS_READ_STRING(rv, stepName)),
		status(mdlPropagationStatusConst(CLS_READ_ENUM(rv, status))),
		state(*reinterpret_cast<const cowArrayCOW<State, cowVirtual<State>>*>(rv.ReadObjCow("state", State::TypeId()))),
		procedure(CLS_READ_COW(rv, kprCStepCOW, kprCStep, procedure)),
		m_ClsUid(rv.GetUid())
{

}

template <class State>
void kprCPropagatingState<State>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_PRIM(wv, stepName);
	CLS_WRITE_ENUM(wv, status, mdlPropagationStatusConst);
	CLS_WRITE_COW(wv, state);
	CLS_WRITE_COW(wv, procedure);
}

template <class State>
void kprCPropagatingState<State>::InitializeMetadata(clsClassRegistrar& reg)
{
	reg.CreateClassMD(typArchCompTable::GetName(kprCPropagatingState<State>::TypeId()),
		kprCPropagatingState<State>::TypeId(),
		831,
		kprCPropagatingState<State>::Ctor,
		typNONE)
		.AddDtor(kprCPropagatingState<State>::Dtor)
		.CLS_ATTR_STRING(stepName)
		.CLS_ATTR_ENUM(status)
		.CLS_ATTR_COW(state, State)
		.CLS_ATTR_COW(procedure, kprCStep);
}


#endif