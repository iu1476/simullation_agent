#ifndef omiSingletonBase_T
#define omiSingletonBase_T

#include <omiSingletonBase.h>

template <class Class>
Class* omiSingletonBase<Class>::instance = 0;

template <class Class>
omiSingletonBase<Class>::omiSingletonBase()
{
	omiSingletonBase<Class>::instance = static_cast<Class*>(this);
}

template <class Class>
void omiSingletonBase<Class>::Finalize()
{
	if (instance)
	{
		delete instance;
		instance = 0;
	}
}

#endif