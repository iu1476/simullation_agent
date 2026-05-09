#include <romWriteMapInt2Prim.h>
#include <romTransporter.h>

template <class T, class A>
romWriteMapInt2Prim<T, A>::romWriteMapInt2Prim(romTransporter& transporter)
	:	clsWriteMapInt2Prim<T>(),
		m_Array(transporter.Database())
{

}

template <class T, class A>
romWriteMapInt2Prim<T, A>::romWriteMapInt2Prim(romTransporter& transporter, rfmHandle handle)
	:	clsWriteMapInt2Prim<T>(),
		m_Array(transporter.Database(), handle)
{
	m_Array.Truncate(0);
}

template <class T, class A>
romWriteMapInt2Prim<T, A>::~romWriteMapInt2Prim()
{

}

template <class T, class A>
void romWriteMapInt2Prim<T, A>::Write(const int& key, const T& data)
{
	m_Array.Write(key, data);
}