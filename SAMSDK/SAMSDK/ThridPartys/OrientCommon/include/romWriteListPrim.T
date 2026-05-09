#ifndef romWriteListPrim_T
#define romWriteListPrim_T

#include <romWriteListPrim.h>
#include <romTransporter.h>

template <class T, class A>
romWriteListPrim<T, A>::romWriteListPrim(romTransporter& transporter)
	:	clsWriteListPrim<T>(),
		m_Array(transporter.Database())
{

}

template <class T, class A>
romWriteListPrim<T, A>::romWriteListPrim(romTransporter& transporter, rfmHandle handle)
	:	clsWriteListPrim<T>(),
		m_Array(transporter.Database(), handle)
{
	m_Array.Truncate(0);
}

template <class T, class A>
romWriteListPrim<T, A>::~romWriteListPrim()
{
	m_Array.Flush();
}

template <class T, class A>
void romWriteListPrim<T, A>::Write(const T& data)
{
	m_Array.Write(&data, 1);
}

template <class T, class A>
void romWriteListPrim<T, A>::Write(const T* data, int size)
{
	m_Array.Write(data, size);
}


#endif