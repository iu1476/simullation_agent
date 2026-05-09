// Begin local includes
#ifndef resHolder_T
#define resHolder_T
#include <resHolder.h>

template <class Type>
resHolder<Type>::resHolder(Type* ptr, int size, int nColumns)
     : array(0)
{
     array = new mdlFlatArray<Type>();
     mdlFlatArray<Type>& data = const_cast<mdlFlatArray<Type>&>(array.ConstGet());
     data.SetPtr(ptr);
     data.SetSize(size);
     data.SetWidth(nColumns);
}

template <class Type>
resHolder<Type>::resHolder()
     : array(0)
{
     array = new mdlFlatArray<Type>();
}

template <class Type>
resHolder<Type>::resHolder(const resHolder<Type>& c)
     : array(c.array)
{

}

template <class Type>
resHolder<Type>::~resHolder()
{

}

template <class Type>
resHolder<Type>& resHolder<Type>::operator=(Type* ptr)
{
     mdlFlatArray<Type>& data = const_cast<mdlFlatArray<Type>&>(array.ConstGet());
     data.SetPtr(ptr);
     return *this;
}

template <class Type>
resHolder<Type>& resHolder<Type>::operator=(const resHolder<Type>& rhs)
{
     array = rhs.array;
     return *this;
}

template <class Type>
void resHolder<Type>::SetNumComponents(int numComp)
{
     mdlFlatArray<Type>& data = const_cast<mdlFlatArray<Type>&>(array.ConstGet());
     data.SetWidth(numComp);
}

template <class Type>
void resHolder<Type>::SetSize(int size)
{
     mdlFlatArray<Type>& data = const_cast<mdlFlatArray<Type>&>(array.ConstGet());
     data.SetSize(size);
}

#include <mdlFlatArray.T>
#include <cowCOW.T>

#endif