#ifndef mdlPropagatingAttribute_T
#define mdlPropagatingAttribute_T

#include <mdlPropagatingAttribute.h>

#include <clsClassRegistrar.h>
#include <clsTypeAdapter.h>
#include <clsWriteVisitor.h>
#include <clsReadVisitor.h>

#include <nexAssertException.h>
#include <nexTextException.h>

template <class Value>
mdlPropAttr<Value>::mdlPropAttr()
	: val(), state(mdl_UNSET_ATT), m_ClsUid(clsUid::AllocateUid())
{

}
template <class Value>
mdlPropAttr<Value>::mdlPropAttr(const Value& value)
	: val(value), state(mdl_UNSET_ATT), m_ClsUid(clsUid::AllocateUid())
{

}

template <class Value>
mdlPropAttr<Value>::~mdlPropAttr()
{

}

template <class Value>
mdlPropAttr<Value>& mdlPropAttr<Value>::operator=(const Value& value)
{
	val = value;
	state = mdl_MODIFIED_ATT;
	return *this;
}

template <class Value>
mdlPropAttr<Value>& mdlPropAttr<Value>::operator=(const mdlPropAttributeStateEnm& attrState)
{
	if (attrState == mdl_UNSET_ATT || attrState == mdl_MODIF_CONDITION_ATT)
		mdlPropAttr<Value>::Zero();
	state = attrState;

	return *this;
}

template <class Value>
bool mdlPropAttr<Value>::operator==(const mdlPropAttr<Value>& prop) const
{
	return val == prop.val && state == prop.state;
}

template <class Value>
bool mdlPropAttr<Value>::operator!=(const mdlPropAttr<Value>& prop) const
{
	return val != prop.val || state != prop.state;

}

template <class Value>
bool mdlPropAttr<Value>::operator==(const Value& value) const
{
	return val == value;
}

template <class Value>
bool mdlPropAttr<Value>::operator!=(const Value& value) const
{
	return val != value;
}

template <class Value>
bool mdlPropAttr<Value>::operator==(mdlPropAttributeStateEnm attrState) const
{
	return state == attrState;
}

template <class Value>
bool mdlPropAttr<Value>::operator!=(mdlPropAttributeStateEnm attrState) const
{
	return state != attrState;
}

template <class Value>
void mdlPropAttr<Value>::Propagate()
{
	if (state == mdl_MODIFIED_ATT)
		state = mdl_PROPAGATED_ATT;
	else if (state == mdl_MODIF_CONDITION_ATT)
		state = mdl_UNSET_ATT;
}

template <class Value>
void mdlPropAttr<Value>::Modify(const mdlPropAttr<Value>& prop)
{
	if (prop.state == mdl_MODIFIED_ATT || prop.state == mdl_MODIF_CONDITION_ATT)
	{
		state = prop.state;
		val = prop.val;
	}

}
template <class Value>
void mdlPropAttr<Value>::SetStatus(const char* attName, const mdlPropAttributeStateConst& setting, bool beingCreated)
{
	// todo
	if (beingCreated)
	{
		if (setting != mdl_PROPAGATED_ATT && setting && setting != mdl_MODIFIED_ATT)
			SAM_THROW(nexTextException("Error: Invalid attribute state when being created."));
		if (setting == mdl_UNSET_ATT || setting == mdl_MODIFIED_ATT)
		{
			Zero();
			state = setting;
		}
	}
	else
	{
		if (setting != mdl_PROPAGATED_ATT && setting != mdl_MODIF_CONDITION_ATT && setting != mdl_MODIFIED_ATT)
			 SAM_THROW(nexTextException("Error: Invalid attribute state when not being created."));
		if (setting == mdl_MODIF_CONDITION_ATT || setting == mdl_MODIFIED_ATT)
		{
			Zero();
			state = setting;
		}
	}
}

template <class Value>
void mdlPropAttr<Value>::ForceState(mdlPropAttributeStateEnm attrState)
{
	state = attrState;
}

template <class Value>
Value& mdlPropAttr<Value>::Get()
{
	state = mdl_MODIFIED_ATT;
	return val;
}

template <class Value>
const Value& mdlPropAttr<Value>::ConstGet() const
{
	return val;
}

template <class Value>
bool mdlPropAttr<Value>::IsModified() const
{
	return state == mdl_MODIFIED_ATT || state == mdl_MODIF_CONDITION_ATT;
}

template <class Value>
bool mdlPropAttr<Value>::IsConditionModified() const
{
	return state == mdl_MODIF_CONDITION_ATT;
}
template <class Value>
bool mdlPropAttr<Value>::IsActive() const
{
	return state == mdl_MODIFIED_ATT || state == mdl_PROPAGATED_ATT;
}
template <class Value>
bool mdlPropAttr<Value>::IsFree() const
{
	return state == mdl_UNSET_ATT || state == mdl_MODIF_CONDITION_ATT;
}

template <class Value>
typTypeTag mdlPropAttr<Value>::DynTypeId() const
{
	return mdlPropAttr<Value>::TypeId();
}

template <class Value>
void* mdlPropAttr<Value>::Ctor(clsReadVisitor& rv)
{
	return new mdlPropAttr<Value>(rv);
}
template <class Value>
void mdlPropAttr<Value>::Dtor(clsIntCOW* cow)
{
	if (cow)
		delete reinterpret_cast<cowCOW<mdlPropAttr<Value>, cowDirect< mdlPropAttr<Value> > >*>(cow);
}

template <class Value>
void mdlPropAttr<Value>::NewUid()
{
	m_ClsUid.NewUid();
}

#include <cowCOW.T>

#endif