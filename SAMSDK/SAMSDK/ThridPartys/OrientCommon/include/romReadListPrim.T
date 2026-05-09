#ifndef romReadListPrim_T
#define romReadListPrim_T

// Begin local includes

#include <romReadListPrim.h>
#include <romTransporter.h>

template <class T, class A>
romReadListPrim<T, A>::romReadListPrim(romTransporter& transporter, const rfmHandle& handle, int columns)
	:	clsReadListPrim<T>(),
		m_Array(transporter.Database(), handle),
		m_Columns(columns)
{

}



template <class T, class A>
romReadListPrim<T, A>::~romReadListPrim()
{

}

template <class T, class A>
int romReadListPrim<T, A>::Size(void)
{
	return m_Array.Length();
}

template <class T, class A>
int romReadListPrim<T, A>::Columns(void)
{
	return m_Columns;
}

template <class T, class A>
int romReadListPrim<T, A>::Next(void)
{
	return m_Array.Read(&m_Data, 1);
}

template <class T, class A>
T romReadListPrim<T, A>::Read(void)
{
	return m_Data;
}

template <class T, class A>
int romReadListPrim<T, A>::Read(T* data, int size)
{
	return m_Array.Read(data, size);
}

#endif
