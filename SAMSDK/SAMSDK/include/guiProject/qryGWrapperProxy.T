#ifndef qryGWrapperProxy_T
#define qryGWrapperProxy_T

#include <qryGWrapperProxy.h>
#include <omuPrimWrapper.h>

template <class T>
qryGWrapperProxy<T>::~qryGWrapperProxy()
{
	// do nothing
}


template <class T>
const T& qryGWrapperProxy<T>::ConstGet()
{
	CheckWrapper();
	return *static_cast<const T*>(wrapper->ObjectPtr());
}

#endif