#ifndef hdfWriteMapInt2Prim_T
#define hdfWriteMapInt2Prim_T

#include <hdfWriteMapInt2Prim.h>
#include <hdfTypeTraits.h>

template <class T, class A, class I>
hdfWriteMapInt2Prim<T, A, I>::hdfWriteMapInt2Prim(const hid_t& id)
	: clsWriteMapInt2Prim<T>(), group_id(id)
{

}

template <class T, class A, class I>
hdfWriteMapInt2Prim<T, A, I>::~hdfWriteMapInt2Prim()
{

	hsize_t size = m_Array.Size();

	hid_t space_id = H5Screate_simple(1, &size, NULL);
	
	hid_t keys_id = H5Dcreate(group_id, "__keys__", H5T_NATIVE_INT, space_id, H5P_DEFAULT, H5P_DEFAULT, H5P_DEFAULT);
	hid_t values_id = H5Dcreate(group_id, "__values__", hdfTypeTraits<T>::getMemoryType(), space_id, H5P_DEFAULT, H5P_DEFAULT, H5P_DEFAULT);

	if (m_Array.Size() > 0)
	{
		int* key_buffer = new int[size];
		T* val_buffer = new T[size];

		int pos = 0;

		I iter(m_Array);
		iter.First();
		while (!iter.IsDone())
		{
			key_buffer[pos] = iter.CurrentKey();
			val_buffer[pos] = iter.CurrentValue();

			++pos;

			iter.Next();
		}

		H5Dwrite(keys_id, H5T_NATIVE_INT, H5S_ALL, H5S_ALL, H5P_DEFAULT, key_buffer);
		H5Dwrite(values_id, hdfTypeTraits<T>::getMemoryType(), H5S_ALL, H5S_ALL, H5P_DEFAULT, val_buffer);

		delete[] key_buffer;
		delete[] val_buffer;
	}

	H5Sclose(space_id);

	H5Dclose(keys_id);
	H5Dclose(values_id);
}


template <class T, class A, class I>
void hdfWriteMapInt2Prim<T, A, I>::Write(const int& key, const T& data)
{
	m_Array.Insert(key, data);
}

template <class T, class A, class I>
bool hdfWriteMapInt2Prim<T, A, I>::NeedsDeletion() const
{
	return true;
}

#endif
