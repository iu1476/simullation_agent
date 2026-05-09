#ifndef omiBlockedArray_T
#define omiBlockedArray_T

#include <omiBlockedArray.h>
#include <string.h>

template<class T>
void omiBlockedArray<T>::Realloc(uint size)
{
	if (size > blockPointerSize)
	{
		T** oldBlockPointer = blockPointers;
		blockPointers = (T**)malloc(sizeof(T*) * size);
		memset(blockPointers, 0, sizeof(T*) * size);
		memcpy(blockPointers, oldBlockPointer, sizeof(T*) * blockPointerSize);
		free(oldBlockPointer);
		blockPointerSize = size;
	}
}

template<class T>
void omiBlockedArray<T>::Clear()
{
	for (uint i = 0; i < blockPointerSize; ++i)
	{
		if (blockPointers[i])
		{
			delete[] blockPointers[i];
			blockPointers[i] = 0;
		}
	}
}

template<class T>
void omiBlockedArray<T>::BlockInitialize(T* dest)
{
	memset(dest, 0, sizeof(T) * blockSize);
}

template<class T>
void omiBlockedArray<T>::BlockCopy(T* dest, const T* src)
{
	for (int i = 0; i < blockSize; i++)
		dest[i] = src[i];
}

template<class T>
omiBlockedArray<T>::omiBlockedArray(uint init_pointer_sz, uint block_order)
{
	blockOrder = block_order;
	blockSize = 1 << block_order;
	blockModulus = (1 << block_order) - 1;

	if (init_pointer_sz)
	{
		blockPointerInc = init_pointer_sz;
		blockPointerSize = init_pointer_sz;
		blockPointers = (T**)malloc(sizeof(T*) * init_pointer_sz);
		memset(blockPointers, 0, sizeof(T*) * init_pointer_sz);
	}
	else
	{
		blockPointerInc = 128;
		blockPointerSize = 0;
		blockPointers = 0;
	}
}

template<class T>
omiBlockedArray<T>::omiBlockedArray(const omiBlockedArray<T>& blk_array)
{
	blockOrder = blk_array.blockOrder;
	blockSize = blk_array.blockSize;
	blockModulus = blk_array.blockModulus;
	blockPointerInc = blk_array.blockPointerInc;
	blockPointerSize = blk_array.blockPointerSize;
	if (blockPointerSize)
	{
		blockPointers = (T**)malloc(sizeof(T*) * blockPointerSize);
		for (uint i = 0; i < blockPointerSize; ++i)
		{
			T* block = blk_array.blockPointers[i];
			if (block)
			{
				blockPointers[i] = new T[blockSize];
				for (int j = 0; j < blockSize; ++j)
					blockPointers[i][j] = block[j];
			}
			else
			{
				blockPointers[i] = 0;
			}
		}
	}
	else
	{
		blockPointers = 0;
	}
}

template<class T>
omiBlockedArray<T>::~omiBlockedArray()
{
	Clear();

	if (blockPointers)
	{
		free(blockPointers);
		blockPointers = 0;
	}
}

template<class T>
omiBlockedArray<T>& omiBlockedArray<T>::operator=(const omiBlockedArray<T>& blk_array)
{
	if (this == &blk_array)
		return *this;

	blockPointerInc = blk_array.blockPointerInc;
	if (blockPointerSize == blk_array.blockPointerSize)
	{
		if (blockSize != blk_array.blockSize)
		{
			Clear();
			blockOrder = blk_array.blockOrder;
			blockSize = blk_array.blockSize;
			blockModulus = blk_array.blockModulus;
		}
	}
	else
	{
		Clear();
		if (blockPointers)
		{
			free(blockPointers);
			blockPointers = 0;
		}
		
		blockOrder = blk_array.blockOrder;
		blockSize = blk_array.blockSize;
		blockModulus = blk_array.blockModulus;

		blockPointerSize = blk_array.blockPointerSize;
		if (blockPointerSize)
		{
			blockPointers = (T**)malloc(sizeof(T*) * blockPointerSize);
			memset(blockPointers, 0, sizeof(T*) * blockPointerSize);
		}
		else
		{
			blockPointers = 0;
		}
	}

	for (uint i = 0; i < blockPointerSize; ++i)
	{
		if (blk_array.blockPointers[i])
		{
			if (!blockPointers[i])
				blockPointers[i] = new T[blockSize];

			for (int j = 0; j < blockSize; ++j)
				blockPointers[i][j] = blk_array.blockPointers[i][j];
		}
		else
		{
			if (blockPointers[i])
			{
				delete[] blockPointers[i];
				blockPointers[i] = 0;
			}
		}
	}

	return *this;
}

template<class T>
void omiBlockedArray<T>::SetCell(uint index, const T& value)
{
	uint offset = index >> blockOrder;
	if (offset >= blockPointerSize)
		Realloc(blockPointerInc * (uint((offset - blockPointerSize) / blockPointerInc) + 1) + blockPointerSize);

	if (!blockPointers[offset])
	{
		blockPointers[offset] = new T[blockSize];
		if (std::is_pod<T>::value)
			memset(blockPointers[offset], 0, blockSize * sizeof(T));
		
		//memset(blockPointers[offset], 0, blockSize * sizeof(T));
	}

	blockPointers[offset][index & blockModulus] = value;
}

template<class T>
void omiBlockedArray<T>::DumpArray()
{
	// todo
}

#endif

/*
template class SMABASCOREUTILS_TEMPLATE omiBlockedArray<int>;
template class SMABASCOREUTILS_TEMPLATE omiBlockedArray<double>;
template class SMABASCOREUTILS_TEMPLATE omiBlockedArray<void*>;
*/