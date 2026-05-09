#ifndef hdfWriteMapString2Prim_T
#define hdfWriteMapString2Prim_T

#include <hdfWriteMapString2Prim.h>
#include <hdfTypeTraits.h>

template <class T, class A, class I>
hdfWriteMapString2Prim<T, A, I>::hdfWriteMapString2Prim(const hid_t& id)
	: clsWriteMapString2Prim<T>(), group_id(id)
{

}

template <class T, class A, class I>
hdfWriteMapString2Prim<T, A, I>::~hdfWriteMapString2Prim()
{
	hid_t type_id = H5Tcopy(H5T_C_S1);
	H5Tset_cset(type_id, H5T_CSET_UTF8);
	H5Tset_size(type_id, H5T_VARIABLE);

	hsize_t size = m_Array.Size();

	hid_t space_id = H5Screate_simple(1, &size, NULL);
	
	hid_t keys_id = H5Dcreate(group_id, "__keys__", type_id, space_id, H5P_DEFAULT, H5P_DEFAULT, H5P_DEFAULT);
	hid_t values_id = H5Dcreate(group_id, "__values__", hdfTypeTraits<T>::getMemoryType(), space_id, H5P_DEFAULT, H5P_DEFAULT, H5P_DEFAULT);

	if (m_Array.Size() > 0)
	{
		char** key_buffer = new char* [size];
		T* val_buffer = new T[size];

		int pos = 0;

		I iter(m_Array);
		iter.First();
		while (!iter.IsDone())
		{
			QByteArray arr = iter.CurrentKey().toUtf8();
			key_buffer[pos] = new char[arr.size() + 1];

			strcpy(key_buffer[pos], arr.constData());
			val_buffer[pos] = iter.CurrentValue();

			++pos;

			iter.Next();
		}

		H5Dwrite(keys_id, type_id, H5S_ALL, H5S_ALL, H5P_DEFAULT, key_buffer);
		H5Dwrite(values_id, hdfTypeTraits<T>::getMemoryType(), H5S_ALL, H5S_ALL, H5P_DEFAULT, val_buffer);

		for (pos = 0; pos < size; ++pos)
		{
			delete[] key_buffer[pos];
			key_buffer[pos] = 0;
		}

		delete[] key_buffer;
		delete[] val_buffer;
	}

	H5Tclose(type_id);
	H5Sclose(space_id);

	H5Dclose(keys_id);
	H5Dclose(values_id);
}


template <class T, class A, class I>
void hdfWriteMapString2Prim<T, A, I>::Write(const QString& key, const T& data)
{
	m_Array.Insert(key, data);
}

template <class T, class A, class I>
bool hdfWriteMapString2Prim<T, A, I>::NeedsDeletion() const
{
	return true;
}

#endif
