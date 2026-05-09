#ifndef omiSingleton_T
#define omiSingleton_T

#include <omiSingleton.h>
#include <omiSingletonBase.T>

#include <stdlib.h>

template <class Class>
Class& omiSingleton<Class>::Instance()
{
	Class* result = omiSingletonBase<Class>::Instance();
	if (!result)
	{
		result = new Class();
		if (result != omiSingletonBase<Class>::Instance())
			abort();
	}

	return *result;
}

#endif