#ifndef hdfWriteListPrim_T
#define hdfWriteListPrim_T

#include <hdfWriteListPrim.h>
#include <hdfTypeTraits.h>

template <class T, class A>
hdfWriteListPrim<T, A>::hdfWriteListPrim(const hid_t& id, int col)
	: group_id(id), m_col(col)
{

}

template <class T, class A>
hdfWriteListPrim<T, A>::~hdfWriteListPrim()
{
	int len = m_Array.Length();
	hsize_t size = len;

	hid_t space_id = H5Screate_simple(1, &size, NULL);
	hid_t data_id = H5Dcreate(group_id, "__list__", hdfTypeTraits<T>::getMemoryType(), space_id, H5P_DEFAULT, H5P_DEFAULT, H5P_DEFAULT);
	
	if (len)
	{
		T* data = m_Array.GetCArray(len);
		H5Dwrite(data_id, hdfTypeTraits<T>::getMemoryType(), H5S_ALL, H5S_ALL, H5P_DEFAULT, data);
		delete[] data;
	}

	H5Sclose(space_id);

	space_id = H5Screate(H5S_SCALAR);
	hid_t attr_id = H5Acreate(data_id, "columns", H5T_NATIVE_INT, space_id, H5P_DEFAULT, H5P_DEFAULT);
	H5Awrite(attr_id, H5T_NATIVE_INT, &m_col);
	H5Sclose(space_id);
	H5Aclose(attr_id);

	H5Dclose(data_id);

	m_Array.Clear();
}

template <class T, class A>
void hdfWriteListPrim<T, A>::Write(const T& data)
{
	m_Array.Append(data);
}

template <class T, class A>
void hdfWriteListPrim<T, A>::Write(const T* data, int size)
{
	for (int i = 0; i < size; ++i)
		m_Array.Append(data[i]);
}

template <class T, class A>
bool hdfWriteListPrim<T, A>::NeedsDeletion() const
{
	return true;
}

#endif
