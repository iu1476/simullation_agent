#ifndef resLoadBC_T
#define resLoadBC_T

#include <resLoadBC.h>

#include <clsReadVisitor.h>

template <class T>
resLoadBC<T>::resLoadBC(const resLoadBCDescriptionShortcut& desc)
	:	resLoadBCBase(desc)
{
	// todo
}

template <class T>
resLoadBC<T>::resLoadBC(
	const resLoadBCDescriptionShortcut& desc, 
	resHolder<T> lbcData
)
	:	resLoadBCBase(desc)
{
	// todo
}

template <class T>
resLoadBC<T>::~resLoadBC()
{
	// todo
}

template <class T>
void resLoadBC<T>::Allocate()
{
	// todo
}

template <class T>
T& resLoadBC<T>::Get(const int row, const int column)
{
	return lbcData.Get(row, column);
}

template <class T>
T resLoadBC<T>::ConstGet(const int row, const int column) const
{
	return lbcData.ConstGet(row, column);
}

template <class T>
T* resLoadBC<T>::Get(const int row)
{
	return lbcData.Get(row);
}

template <class T>
void resLoadBC<T>::SetData(resHolder<T> data)
{
	lbcData = data;
}

template <class T>
resLoadBCBase* resLoadBC<T>::Copy() const
{
	return new resLoadBC<T>(*this);
}

template <class T>
void* resLoadBC<T>::Ctor(clsReadVisitor& rv)
{
	return new resLoadBC<T>(rv);
}

template <class T>
resLoadBC<T>::resLoadBC(const clsReadVisitor& rv)
	:	resLoadBCBase(CLS_READ_BASE(rv))
{
	// todo
}

template <class T>
void resLoadBC<T>::DBWrite(const clsWriteVisitor& wv) const
{
	// todo
}

template <class T>
void resLoadBC<T>::InitializeMetadata(clsClassRegistrar& reg)
{
	// todo
}

#endif