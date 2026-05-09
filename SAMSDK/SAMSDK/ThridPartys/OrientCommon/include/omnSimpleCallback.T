#include <omnSimpleCallback.h>

#include <omnCallback.T>

template <class Type>
omnSimpleCallback<Type>::~omnSimpleCallback()
{
	// do nothing
}

template <class Type>
void omnSimpleCallback<Type>::OperationComplete(bool success)
{
	(object->*method)(success);
}