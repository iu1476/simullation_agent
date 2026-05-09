#ifndef hdfAgentListPrim_T
#define hdfAgentListPrim_T

#include <hdfAgentListPrim.h>
#include <hdfTypeTraits.h>

template <class V>
hdfAgentListPrim<V>::hdfAgentListPrim(hid_t group_id, int _mode, int columns)
	: mode(_mode), m_RefCount(0), m_Columns(columns), m_Size(0)
{
	if (mode == 0) // read
	{
		data_id = H5Dopen(group_id, "array", H5P_DEFAULT);
		
		hid_t space_id = H5Dget_space(data_id);

		hid_t attr_id = H5Aopen(data_id, "columns", H5P_DEFAULT);
		H5Aread(attr_id, H5T_NATIVE_INT, &m_Columns);
		H5Aclose(attr_id);

		hsize_t dims;
		H5Sget_simple_extent_dims(space_id, &dims, NULL);

		m_Size = dims;

		H5Sclose(space_id);
	}
	else
	{
		// write
		hid_t plist_id = H5Pcreate(H5P_DATASET_CREATE);
		H5Pset_layout(plist_id, H5D_CHUNKED);
		hsize_t chunk_dims = 1024 * m_Columns;
		H5Pset_chunk(plist_id, 1, &chunk_dims);

		hsize_t dims = 0;
		hsize_t max_dims = H5S_UNLIMITED;
		hid_t space_id = H5Screate_simple(1, &dims, &max_dims);
		
		data_id = H5Dcreate(group_id, "array", hdfTypeTraits<V>::getMemoryType(), space_id, H5P_DEFAULT, plist_id, H5P_DEFAULT);
		
		H5Sclose(space_id);
		H5Pclose(plist_id);

		space_id = H5Screate(H5S_SCALAR);
		hid_t attr_id = H5Acreate(data_id, "columns", H5T_NATIVE_INT, space_id, H5P_DEFAULT, H5P_DEFAULT);
		H5Awrite(attr_id, H5T_NATIVE_INT, &m_Columns);
		H5Sclose(space_id);
		H5Aclose(attr_id);

	}
}

template <class V>
hdfAgentListPrim<V>::~hdfAgentListPrim()
{
	H5Dclose(data_id);
}

template <class V>
int hdfAgentListPrim<V>::Size(void) const
{
	return m_Size;
}

template <class V>
int hdfAgentListPrim<V>::Columns(void) const
{
	return m_Columns;
}

template <class V>
int hdfAgentListPrim<V>::Snap(void)
{
	// do nothing
	return 0;
}

template <class V>
void hdfAgentListPrim<V>::Flush(void)
{
	H5Dflush(data_id);
}

template <class V>
void hdfAgentListPrim<V>::Store(int base, int len, const V* data)
{
	int newSize = base + len;
	if (newSize > m_Size)
	{
		hsize_t newDim = newSize;
		H5Dset_extent(data_id, &newDim);
		m_Size = newSize;
	}

	hid_t sel_space = H5Dget_space(data_id);
	hsize_t start = base;
	hsize_t count = len;
	hid_t mem_space = H5Screate_simple(1, &count, NULL);
	H5Sselect_hyperslab(sel_space, H5S_seloper_t::H5S_SELECT_SET, &start, NULL, &count, NULL);
	H5Dwrite(data_id, hdfTypeTraits<V>::getMemoryType(), mem_space, sel_space, H5P_DEFAULT, data);

	H5Sclose(mem_space);
	H5Sclose(sel_space);

}

template <class V>
int hdfAgentListPrim<V>::Fetch(int base, int len, V* data)
{
	int result = (base + len) > m_Size ? (m_Size - base) : len;
	if (result > 0)
	{
		hid_t sel_space = H5Dget_space(data_id);
		hsize_t start = base;
		hsize_t count = result;
		hid_t mem_space = H5Screate_simple(1, &count, NULL);
		H5Sselect_hyperslab(sel_space, H5S_seloper_t::H5S_SELECT_SET, &start, NULL, &count, NULL);
		H5Dread(data_id, hdfTypeTraits<V>::getMemoryType(), mem_space, sel_space, H5P_DEFAULT, data);
		
		H5Sclose(mem_space);
		H5Sclose(sel_space);
	
	}
	return result;
}

template <class V>
void hdfAgentListPrim<V>::RefCountInc(void)
{
	++m_RefCount;
}

template <class V>
void hdfAgentListPrim<V>::RefCountDec(void)
{
	--m_RefCount;
}

template <class V>
int hdfAgentListPrim<V>::GetRefCount(void) const
{
	return m_RefCount;
}

template <class V>
int hdfAgentListPrim<V>::ReadOnly(void) const
{
	return 0;
}

template <class V>
void hdfAgentListPrim<V>::RegisterPC(clsPC* pc) const
{
	// do nothing
	// m_PCListAnchor.Link(pc);
}

#endif
