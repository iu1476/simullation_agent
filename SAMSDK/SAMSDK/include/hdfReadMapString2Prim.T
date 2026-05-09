#ifndef hdfReadMapString2Prim_T
#define hdfReadMapString2Prim_T

#include <hdfReadMapString2Prim.h>
#include <hdfTypeTraits.h>

template <class T, class A, class I>
hdfReadMapString2Prim<T, A, I>::hdfReadMapString2Prim(const hid_t& id)
	: iter(0), m_size(0), m_Data(0), first(true)
{
	hid_t key_id = H5Dopen(id, "__keys__", H5P_DEFAULT);
	hid_t val_id = H5Dopen(id, "__values__", H5P_DEFAULT);

	hid_t space_id = H5Dget_space(key_id);

	hsize_t ndim;
	H5Sget_simple_extent_dims(space_id, &ndim, NULL);
	m_size = ndim;

	if (m_size)
	{

		hid_t key_type_id = H5Dget_type(key_id);
		hid_t val_type_id = H5Dget_type(val_id);

		char** key_buffer = (char**)malloc(sizeof(char*) * m_size);

		T* val_buffer = (T*)malloc(sizeof(T) * m_size);

		H5Dread(key_id, key_type_id, H5S_ALL, H5S_ALL, H5P_DEFAULT, key_buffer);
		H5Dread(val_id, val_type_id, H5S_ALL, H5S_ALL, H5P_DEFAULT, val_buffer);

		for (int i = 0; i < m_size; ++i)
		{
			m_Array.Insert(key_buffer[i], val_buffer[i]);
			free(key_buffer[i]);
		}

		free(key_buffer);
		free(val_buffer);

		H5Tclose(key_type_id);
		H5Tclose(val_type_id);

	}

	H5Sclose(space_id);
	H5Dclose(key_id);
	H5Dclose(val_id);

	iter = new I(m_Array);
}
template <class T, class A, class I>
hdfReadMapString2Prim<T, A, I>::~hdfReadMapString2Prim()
{
	if (iter)
		delete iter;
}

template <class T, class A, class I>
int hdfReadMapString2Prim<T, A, I>::Size(void)
{
	return m_size;
}

template <class T, class A, class I>
int hdfReadMapString2Prim<T, A, I>::Next(void)
{
	if (!iter)
		return 0;

	if (first)
	{
		iter->First();
		first = false;
	}
	else
	{
		iter->Next();
	}

	return !iter->IsDone();
}

template <class T, class A, class I>
T hdfReadMapString2Prim<T, A, I>::Read(void)
{
	if (iter)
		return iter->CurrentValue();
	else
		return m_Data;
}

template <class T, class A, class I>
QString hdfReadMapString2Prim<T, A, I>::ReadKey(void)
{
	if (iter)
		return iter->CurrentKey();
	else
		return m_Key;
}

#endif
