#ifndef omiUintTable_T
#define omiUintTable_T

#include <omiUintTable.h>
#include <omiBlockedArray.T>
#include <omiUintTableBlock.T>

template <class Value>
omiUintTable<Value>::omiUintTable()
{
	tableSize = 0;
	currentBlockSize = 2;
	keyModulus = (1 << 20) - 1;
	keyShift = 20;
	initPointerSz = 24;
	blockOrder = 10;

	tableBlocks = (omiUintTableBlock<Value> **)malloc(2 * sizeof(omiUintTableBlock<Value> *));
	memset(tableBlocks, 0, 2 * sizeof(omiUintTableBlock<Value> *)); 
}

template <class Value>
omiUintTable<Value>::omiUintTable(unsigned int high_bit, unsigned int mid_bit, unsigned int init_pointer_sz)
{
	Initialize(high_bit, mid_bit, init_pointer_sz);
}

template <class Value>
omiUintTable<Value>::~omiUintTable()
{
	Clear();
	free(tableBlocks);
	tableBlocks = 0;
}

template <class Value>
bool omiUintTable<Value>::Remove(unsigned int key)
{
	uint offset = key >> keyShift;
	if (offset >= currentBlockSize)
		return false;

	omiUintTableBlock<Value>* block = tableBlocks[offset];
	if (!block)
		return false;

	bool result = block->Remove(key & keyModulus);
	if (!block->Size())
	{
		delete block;
		tableBlocks[offset] = 0;
	}

	if (result)
	{
		--tableSize;
	}

	return result;
}

template <class Value>
bool omiUintTable<Value>::Insert(unsigned int key, const Value& value)
{
	uint offset = key >> keyShift;
	if (offset >= currentBlockSize)
	{
		int newBlockSize = (((offset >> 6) + 1) << 6);
		omiUintTableBlock<Value>** oldBlocks = tableBlocks;
		tableBlocks = (omiUintTableBlock<Value> **)malloc(newBlockSize * sizeof(omiUintTableBlock<Value> *));
		memset(tableBlocks, 0, newBlockSize * sizeof(omiUintTableBlock<Value> *));
		memcpy(tableBlocks, oldBlocks, currentBlockSize * sizeof(omiUintTableBlock<Value> *));
		free(oldBlocks);
		currentBlockSize = newBlockSize;
	}

	omiUintTableBlock<Value>* block = tableBlocks[offset];
	if (!block)
	{
		block = new omiUintTableBlock<Value>(initPointerSz, blockOrder);
		tableBlocks[offset] = block;
	}

	bool result = block->Insert(key & keyModulus, value);
	if (result)
		++tableSize;

	return result;
}

// Clear the Map
template <class Value>
void omiUintTable<Value>::Clear()
{
	tableSize = 0;
	for (int i = 0; i < currentBlockSize; ++i)
	{
		if (tableBlocks[i])
		{
			delete tableBlocks[i];
			tableBlocks[i] = 0;
		}
	}
}

//Deep copy of this
template <class Value>
omiUintTable<Value>* omiUintTable<Value>::Copy() const
{
	omiUintTable<Value>* result = new omiUintTable<Value>(*this);
	return result;
}

template <class Value>
void omiUintTable<Value>::Initialize(unsigned int high_bit, unsigned int mid_bit, unsigned int init_pointer_sz)
{
	tableSize = 0;
	currentBlockSize = 2;
	keyShift = 32 - high_bit;
	keyModulus = (1 << keyShift) - 1;
	initPointerSz = init_pointer_sz;
	blockOrder = 32 - high_bit - mid_bit;

	tableBlocks = (omiUintTableBlock<Value> **)malloc(2 * sizeof(omiUintTableBlock<Value> *));
	memset(tableBlocks, 0, 2 * sizeof(omiUintTableBlock<Value> *));
}

template <class Value>
omiUintTable<Value>::omiUintTable(const omiUintTable<Value>& table)
{
	tableBlocks = 0;
	tableSize = table.tableSize;
	currentBlockSize = table.currentBlockSize;
	keyShift = table.keyShift;
	keyModulus = table.keyModulus;
	initPointerSz = table.initPointerSz;
	blockOrder = table.blockOrder;
	if (currentBlockSize > 0)
	{
		tableBlocks = (omiUintTableBlock<Value> **)malloc(currentBlockSize * sizeof(omiUintTableBlock<Value> *));
		for (int i = 0; i < currentBlockSize; ++i)
		{
			if (table.tableBlocks[i])
				tableBlocks[i] = new omiUintTableBlock<Value>(*(table.tableBlocks[i]));
			else
				tableBlocks[i] = 0;
		}
	}
}

template <class Value>
omiUintTable<Value>& omiUintTable<Value>::operator=(const omiUintTable<Value>& table)
{
	Clear();
	tableBlocks = 0;
	tableSize = table.tableSize;
	currentBlockSize = table.currentBlockSize;
	keyShift = table.keyShift;
	keyModulus = table.keyModulus;
	initPointerSz = table.initPointerSz;
	blockOrder = table.blockOrder;
	if (currentBlockSize > 0)
	{
		tableBlocks = (omiUintTableBlock<Value> **)malloc(currentBlockSize * sizeof(omiUintTableBlock<Value> *));
		for (int i = 0; i < currentBlockSize; ++i)
		{
			if (table.tableBlocks[i])
				tableBlocks[i] = new omiUintTableBlock<Value>(*(table.tableBlocks[i]));
			else
				tableBlocks[i] = 0;
		}

	}
	return *this;
}

template <class Value>
omiUintTableIterator<Value>::omiUintTableIterator(const omiUintTable<Value>& table)
	:	tableRef(table)
{
	
	currentIndex = -2;
	currentBlock = 0;
	currentBlockTrav = 0;
	isDone = false;
	compar = 0;
	tmpArray = 0;
}

template <class Value>
omiUintTableIterator<Value>::omiUintTableIterator(const omiUintTable<Value>& table, int (*cmpFun)(const void*, const void*))
	: tableRef(table)
{
	currentIndex = -2;
	currentBlock = 0;
	currentBlockTrav = 0;
	isDone = false;
	compar = cmpFun;
	tmpArray = 0;
}

template <class Value>
omiUintTableIterator<Value>::~omiUintTableIterator()
{
	if (currentBlockTrav)
		delete currentBlockTrav;
	if (tmpArray)
	{
		for (int i = 0; i < tableRef.tableSize; ++i)
		{
			delete tmpArray[i];
		}
		free(tmpArray);
	}
}

template <class Value>
void omiUintTableIterator<Value>::First()
{
	currentIndex = -1;
	if (compar)
	{
		if (tmpArray)
		{
			if (tableRef.tableSize <= 0)
			{
				isDone = true;
			}
			else
			{
				isDone = false;
				currentIndex = 0;
			}
		}
		else
		{
			if (tableRef.tableSize <= 0)
			{
				isDone = true;
			}
			else
			{
				tmpArray = static_cast<omiUintTableNode<Value>**>(malloc(sizeof(omiUintTableNode<Value>*) * tableRef.tableSize));
				memset(tmpArray, 0, sizeof(omiUintTableNode<Value>*) * tableRef.tableSize);
				int index = 0;

				omiUintTableIterator<Value> iterator(tableRef);
				iterator.First();
				while (!iterator.IsDone())
				{
					tmpArray[index] = new omiUintTableNode<Value>(iterator.CurrentKey(), &iterator.CurrentValue());
					iterator.Next();
					++index;
				}
				qsort(tmpArray, tableRef.tableSize, sizeof(omiUintTableNode<Value>*), compar);
				isDone = false;
				currentIndex = 0;
			}
		}

	}
	else
	{
		isDone = (NextBlock() == 0);
	}
}

template <class Value>
void omiUintTableIterator<Value>::Next()
{
	if (compar)
		isDone = (++currentIndex == tableRef.tableSize);
	else
	{
		if (currentBlockTrav)
		{
			if (!currentBlockTrav->Next(currentKey))
				isDone = (NextBlock() == 0);
		}
	}
}
template <class Value>
void omiUintTableIterator<Value>::Last()
{
	if (compar)
	{
		isDone = false;
		currentIndex = tableRef.tableSize - 1;
	}
	else
	{
		currentIndex = tableRef.currentBlockSize;
		isDone = (PreviousBlock() == 0);
	}
}

template <class Value>
void omiUintTableIterator<Value>::Previous()
{
	if (compar)
	{
		if (currentIndex)
		{
			isDone = false;
			--currentIndex;
		}
		else
		{
			currentIndex = 0;
			isDone = false;
		}
	}
	else
	{
		if (currentBlockTrav)
		{
			if (!currentBlockTrav->Prev(currentKey))
				isDone = (PreviousBlock() == 0);
		}
	}
}

template <class Value>
const Value& omiUintTableIterator<Value>::CurrentValue() const
{
	if (compar)
		return *(tmpArray[currentIndex]->value);
	else
		return currentBlock->ConstGet(currentKey);
}

template <class Value>
unsigned int omiUintTableIterator<Value>::CurrentKey() const
{
	if (compar)
		return tmpArray[currentIndex]->key;
	else
		return currentKey + currentOffset;
}

template <class Value>
bool omiUintTableIterator<Value>::IsDone() const
{
	return isDone;
}

template <class Value>
bool omiUintTableIterator<Value>::NextBlock()
{
	++currentIndex;
	while (currentIndex < tableRef.currentBlockSize)
	{
		if (tableRef.tableBlocks[currentIndex])
			break;
		++currentIndex;
	}

	if (currentIndex >= tableRef.currentBlockSize)
		return false;

	currentOffset = currentIndex << tableRef.keyShift;
	currentBlock = tableRef.tableBlocks[currentIndex];

	if (currentBlockTrav)
		delete currentBlockTrav;

	currentBlockTrav = new omiBlkBitVectTrav(&currentBlock->tableMask);
	return currentBlockTrav->First(currentKey);
}

template <class Value>
bool omiUintTableIterator<Value>::PreviousBlock()
{
	while (--currentIndex > -1)
	{
		if (tableRef.tableBlocks[currentIndex])
			break;
	}

	if (currentIndex < 0)
		return false;

	currentOffset = currentIndex << tableRef.keyShift;
	currentBlock = tableRef.tableBlocks[currentIndex];

	if (currentBlockTrav)
		delete currentBlockTrav;

	currentBlockTrav = new omiBlkBitVectTrav(&currentBlock->tableMask);
	return currentBlockTrav->Last(currentKey);
}

#endif