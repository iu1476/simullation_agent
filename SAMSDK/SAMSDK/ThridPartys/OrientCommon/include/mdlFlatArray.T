#ifndef mdlFlatArray_T
#define mdlFlatArray_T

#include <mdlFlatArray.h>
#include <nexTextException.h>

template <class Type>
mdlFlatArray<Type>::mdlFlatArray(int l, int w)
	:	size(l * w),
		width(w),
		ptr((Type*)malloc(size * sizeof(Type)))
{

}

template <class Type>
mdlFlatArray<Type>::mdlFlatArray()
	:	size(0),
		width(0),
		ptr(0)
{

}

template <class Type>
mdlFlatArray<Type>::~mdlFlatArray()
{
	if (ptr)
	{
		free(ptr);
		ptr = 0;
	}
}

template <class Type>
void mdlFlatArray<Type>::SetPtr(Type* newPtr)
{
	if (ptr)
		free(ptr);

	ptr = newPtr;
}

template <class Type>
void mdlFlatArray<Type>::SetSize(int sz)
{
	size = sz;
}

template <class Type>
mdlFlatArray<Type>* mdlFlatArray<Type>::Copy() const
{
	nexTextException e(QT_TR_NOOP_UTF8("Cannot copy a flat array."));
	e.Throw(__FILE__, __LINE__);

	return 0;
}

#endif