#ifndef omiSingletonExplicit_T
#define omiSingletonExplicit_T

#include <omiSingletonExplicit.h>
#include <omiSingletonBase.T>

template <class Class>
Class& omiSingletonExplicit<Class>::Instance()
{
	return *omiSingletonBase<Class>::Instance();
}

#endif /* omi_SingletonExplicit_h */
