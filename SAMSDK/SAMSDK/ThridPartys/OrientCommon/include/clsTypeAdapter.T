#ifndef clsTypeAdapter_T
#define clsTypeAdapter_T

#include <clsTypeAdapter.h>

template <class T>
clsAbsTypeAdapter<T>::clsAbsTypeAdapter(const QString& name,int version ,typTypeTag bcid )
	:clsClassMetadata(name, T::TypeId(), version, 0, bcid)
{

}
template <class T>
void clsAbsTypeAdapter<T>::DBWrite(const void *ptr, const clsWriteVisitor &wv) const
{
	reinterpret_cast<const T*>(ptr)->DBWrite(wv);
}
template <class T>
void clsAbsTypeAdapter<T>::Delete(void *ptr) const
{
	if (ptr)
	{
		delete reinterpret_cast<T*>(ptr);
		ptr = 0;
	}
}

template <class T>
clsTypeAdapter<T>::clsTypeAdapter(const QString& name, int version, typTypeTag bcid)
	: clsAbsTypeAdapter<T>(name, version, bcid)
{

}

// Overrides for virtual functions
template <class T>
void* clsTypeAdapter<T>::Ctor(const clsReadVisitor& rv) const
{
	return new T(rv);
}

#endif