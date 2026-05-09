#ifndef omiUintTableBlock_T
#define omiUintTableBlock_T
#include <omiUintTableBlock.h>

template <class Value>
omiUintTableBlock<Value>::omiUintTableBlock(unsigned int init_pointer_sz, unsigned int block_size)
	:	omiBlockedArray<Value>(init_pointer_sz, block_size)
{

}

template <class Value>
omiUintTableBlock<Value>::omiUintTableBlock(const omiUintTableBlock<Value>& tableblock)
	:	omiBlockedArray<Value>(tableblock),
		tableMask(tableblock.tableMask)
{

}

template <class Value>
omiUintTableBlock<Value>::~omiUintTableBlock()
{

}

template <class Value>
void omiUintTableBlock<Value>::Clear()
{
	tableMask.Clear();
	omiBlockedArray<Value>::Clear();
}

#endif
