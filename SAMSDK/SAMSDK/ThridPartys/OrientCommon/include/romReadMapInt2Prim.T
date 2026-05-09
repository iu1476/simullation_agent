#ifndef romReadMapInt2Prim_T
#define romReadMapInt2Prim_T

#include <romReadMapInt2Prim.h>
#include <romTransporter.h>

template <class T, class A>
romReadMapInt2Prim<T, A>::romReadMapInt2Prim(romTransporter& transporter, const rfmHandle& handle)
	:	clsReadMapInt2Prim<T>(),
		m_Array(transporter.Database(), handle)
{

}

template <class T, class A>
romReadMapInt2Prim<T, A>::~romReadMapInt2Prim()
{

}



template <class T, class A>
int romReadMapInt2Prim<T, A>::Size(void)
{
	return m_Array.Length();
}

template <class T, class A>
int romReadMapInt2Prim<T, A>::Next(void)
{
	return m_Array.Read(m_Key, m_Data);
}

template <class T, class A>
T romReadMapInt2Prim<T, A>::Read(void)
{
	return m_Data;
}

template <class T, class A>
int romReadMapInt2Prim<T, A>::ReadKey(void)
{
	return m_Key;
}

#endif