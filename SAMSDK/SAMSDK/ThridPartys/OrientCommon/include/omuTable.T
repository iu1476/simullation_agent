#ifndef omuTable_T
#define omuTable_T

#include <omuTable.h>
#include <omuVarrayInt.h>

template<class T>
omuTable<T>::omuTable()
{
	initial_size = 16;
	growth_ratio = 2.0;
	size = initial_size;
	length = 0;
	table = new Entry[initial_size];
};

template<class T>
omuTable<T>::omuTable(int initialSize, double growRatio)
{
	initial_size = initialSize;
	growth_ratio = growRatio;
	size = initial_size;
	length = 0;
	table = new Entry[initial_size];
}

template<class T>
omuTable<T>::~omuTable()
{
	delete[] table;
	table = 0;
}

template<class T>
bool omuTable<T>::Get(int i, T* vp) const
{
	if (length)
	{
		if (table[0].index <= i && table[length - 1].index >= i)
		{
			if (table[0].index == i)
			{
				*vp = table[0].value;
				return true;
			}

			int pos = i - table[0].index;
			if (pos > length - 1)
				pos = length - 1;
			while (pos > 0)
			{
				if (table[pos].index < i)
					break;
				if (table[pos].index == i)
				{
					*vp = table[pos].value;
					return true;
				}
				--pos;
			}
		}
	}
	return false;
}

template<class T>
bool omuTable<T>::Add(int i, T v)
{
	int pos = length;

	if (length)
	{
		if (table[0].index == i)
		{
			return false;
		}
		else if (table[0].index < i)
		{
			pos = i - table[0].index;
			if (pos > length - 1)
				pos = length - 1;

			while (pos > 0)
			{
				if (table[pos].index < i)
					break;

				if (table[pos].index == i)
					return false;

				--pos;
			}
			++pos;
		}
		else
		{
			pos = 0;
		}
	}

	Entry e;
	e.index = i;
	e.value = v;
	if (InsertEntry(pos, e))
	{
		++length;
		return true;
	}

	return false;
}

template<class T>
bool omuTable<T>::Set(int i, T v)
{
	if (length)
	{
		if (table[0].index <= i && table[length - 1].index >= i)
		{
			if (table[0].index == i)
			{
				Entry e;
				e.index = i;
				e.value = v;
				return InsertEntry(0, e);
			}
			if (table[0].index < i)
			{
				int n = i - table[0].index;
				if (n > (length - 1))
					n = length - 1;

				if (table[n].index == i)
				{
					Entry e;
					e.index = i;
					e.value = v;
					return InsertEntry(n, e);
				}
				if (table[n].index > i && n > 0)
				{
					for (int index = n; index > 0; --index)
					{
						if (table[index].index < i)
							break;
						if (table[index].index == i)
						{
							Entry e;
							e.index = i;
							e.value = v;
							return InsertEntry(index, e);
						}
					}
				}
			}
		}
	}
	return false;
}
template<class T>
bool omuTable<T>::Remove(int i)
{
	if (length)
	{
		if (table[0].index <= i && table[length - 1].index >= i)
		{
			if (table[0].index == i)
			{
				RemoveEntry(0);
				return true;
			}

			int pos = i - table[0].index;
			if (pos > length - 1)
				pos = length - 1;

			while (pos > 0)
			{
				if (table[pos].index < i)
					break;

				if (table[pos].index == i)
				{
					RemoveEntry(pos);
					return true;
				}

				--pos;
			}
		}
	}
	return false;
}
template<class T>
bool omuTable<T>::Exists(int i) const
{
	if (length)
	{
		if (table[0].index <= i && table[length - 1].index >= i)
		{
			if (table[0].index == i)
				return true;

			int pos = i - table[0].index;
			if (pos > length - 1)
				pos = length - 1;

			while (pos > 0)
			{
				if (table[pos].index < i)
					break;

				if (table[pos].index == i)
					return true;

				--pos;
			}
		}
	}
	return false;
}
template<class T>
bool omuTable<T>::GetEntry(int n, int& i, T& v) const
{
	if (n >= length)
		return false;

	i = table[n].index;
	v = table[n].value;

	return true;
}
template<class T>
bool omuTable<T>::GetEntries(int* np, int** ipp, T** vpp) const
{
	*np = length;

	if (length)
		return false;

	if (ipp)
	{
		*ipp = new int[length];
		if (vpp)
		{
			*vpp = new T[length];
			for (int i = 0; i < length; ++i)
			{
				(*ipp)[i] = table[i].index;
				(*vpp)[i] = table[i].value;

			}
		}
		else
		{
			for (int i = 0; i < length; ++i)
				(*ipp)[i] = table[i].index;
		}
	}

	return true;
}


template<class T>
void omuTable<T>::GetKeys(omuVarrayInt* out) const
{
	for (int i = 0; i < length; ++i)
		out->Add(table[i].index);
}
template<class T>
int omuTable<T>::Length(void) const
{
	return length;
}

template<class T>
bool omuTable<T>::ClearAll()
{
	if (!length)
		return 0;

	delete[] table;
	table = new Entry[initial_size];
	size = initial_size;

	return false;
}

template<class T>
const T& omuTable<T>::operator[](int i) const
{
	if (!length)
		return table[0].value;

	if (table[0].index >= i)
		return table[0].value;

	if (table[length - 1].index < i)
		return table[length].value;

	int pos = i - table[0].index;
	if (pos > length - 1)
		pos = length - 1;

	if (table[pos].index == i)
		return table[pos].value;

	if (table[pos].index < i)
		return table[length - 1].value;

	while (pos > 0)
	{
		if (table[pos].index < i)
			break;

		if (table[pos].index == i)
			return table[pos].value;

		--pos;
	}

	return table[pos + 1].value;
}

template<class T>
T& omuTable<T>::operator[](int i)
{
	int pos = length;

	if (!length || table[0].index > i)
	{
		Add(i, voidvalue);
		return table[0].value;
	}

	if (table[length - 1].index < i)
	{
		Add(i, voidvalue);
		return table[pos].value;
	}

	if (table[0].index == i)
		return table[0].value;

	pos = i - table[0].index;

	if (pos > length - 1)
		pos = length - 1;

	if (table[pos].index != i)
	{
		if (table[pos].index > i)
		{
			while (pos > 0)
			{
				if (table[pos].index < i)
					break;

				if (table[pos].index == i)
					return table[pos].value;

				--pos;
			}

			pos = pos + 1;
		}
		else
		{
			pos = length - 1;
		}
		Add(i, voidvalue);
		return table[pos].value;
	}

	return table[pos].value;
}

template<class T>
bool omuTable<T>::SetSize(int size_in)
{
	if (size < size_in)
	{
		Entry* newTable = new Entry[size_in];
		size = size_in;
		for (int i = 0; i < length; ++i)
		{
			newTable[i] = table[i];
		}

		if (table)
		{
			delete[] table;
		}

		table = newTable;

		return true;
	}
	return false;
}

template<class T>
bool omuTable<T>::Grow()
{
	return SetSize(growth_ratio * size);
}
template<class T>
bool omuTable<T>::InsertEntry(int pos, Entry e)
{
	if (pos > length || length + 1 == size && !Grow())
		return false;

	for (int i = length; i > pos; --i)
		table[i] = table[i - 1];

	table[pos] = e;

	return true;
}
template<class T>
bool omuTable<T>::RemoveEntry(int pos)
{
	for (int i = pos; i < length - 1; ++i)
	{
		table[i] = table[i + 1];
	}

	--length;

	return true;
}
template<class T>
bool omuTable<T>::FindEntry(int index, int* nump) const
{
	if (!length || table[0].index > index)
	{
		*nump = 0;
		return false;
	}

	if (table[length - 1].index < index)
	{
		*nump = length;
		return false;
	}

	if (table[0].index == index)
	{
		*nump = 0;
		return true;
	}
	else
	{
		int pos = index - table[0].index;
		if (pos > length - 1)
			pos = length - 1;

		if (table[pos].index == index)
		{
			*nump = pos;
			return true;
		}
		else if (table[pos].index >= index)
		{
			while (pos > 0)
			{
				if (table[pos].index < index)
					break;

				if (table[pos].index == index)
				{
					*nump = pos;
					return true;
				}
				--pos;
			}
			*nump = pos + 1;
			return false;
		}
		else
		{
			*nump = length - 1;
			return false;
		}
	}
}

#endif