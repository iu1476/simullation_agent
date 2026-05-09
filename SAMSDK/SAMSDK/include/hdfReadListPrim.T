#ifndef hdfReadListPrim_T
#define hdfReadListPrim_T

#include <hdfReadListPrim.h>
#include <hdfTypeTraits.h>

template <class T>
hdfReadListPrim<T>::hdfReadListPrim(const hid_t& id)
	: m_Columns(1), m_index(-1), m_Array(0), m_size(0)
{
	data_id = H5Dopen(id, "__list__", H5P_DEFAULT);

	hid_t space_id = H5Dget_space(data_id);
	
	hsize_t ndim;
	H5Sget_simple_extent_dims(space_id, &ndim, NULL);

	m_size = ndim;

	if (m_size)
	{
		hid_t type_id = H5Dget_type(data_id);

		m_Array = new T[m_size];

		H5Dread(data_id, type_id, H5S_ALL, H5S_ALL, H5P_DEFAULT, m_Array);

		H5Tclose(type_id);
	}

	H5Sclose(space_id);

	hid_t attr_id = H5Aopen(data_id, "columns", H5P_DEFAULT);
	H5Aread(attr_id, H5T_NATIVE_INT, &m_Columns);
	H5Aclose(attr_id);

	H5Dclose(data_id);
}

template <class T>
hdfReadListPrim<T>::~hdfReadListPrim()
{
	if (m_Array)
		delete[] m_Array;
}

template <class T>
int hdfReadListPrim<T>::Size(void)
{
	return m_size;
}

template <class T>
int hdfReadListPrim<T>::Columns(void)
{
	return m_Columns;
}

template <class T>
int hdfReadListPrim<T>::Next(void)
{
	return ++m_index < m_size;
}

template <class T>
T hdfReadListPrim<T>::Read(void)
{
	return m_Array[m_index];
}

template <class T>
int hdfReadListPrim<T>::Read(T* data, int size)
{
	if (m_index + size >= m_size)
		return 0;

	int pos = 0;
	while (pos < size)
	{
		data[pos] = m_Array[m_index + pos];
		++pos;
	}

	m_index += size;

	return 1;
}
#endif
