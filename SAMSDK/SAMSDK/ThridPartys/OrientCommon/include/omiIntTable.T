#ifndef omiIntTable_T
#define omiIntTable_T

#include <omiIntTable.h>
#include <omiUintTable.T>

template <class Value>
omiIntTable<Value>::omiIntTable()
{
	negative = new omiUintTable<Value>();
	positive = new omiUintTable<Value>();
}

template <class Value>
omiIntTable<Value>::omiIntTable(unsigned int high_bit, unsigned int mid_bit, unsigned int init_pointer_sz)
{
	negative = new omiUintTable<Value>(high_bit, mid_bit, init_pointer_sz);
	positive = new omiUintTable<Value>(high_bit, mid_bit, init_pointer_sz);
}

template <class Value>
omiIntTable<Value>::~omiIntTable()
{
	if (negative)
	{
		delete negative;
		negative = 0;
	}
	if (positive)
	{
		delete positive;
		positive = 0;
	}
}

template <class Value>
omiIntTable<Value>* omiIntTable<Value>::Copy() const
{
	return new omiIntTable<Value>(*this);
}

template <class Value>
omiIntTable<Value>::omiIntTable(const omiIntTable<Value>& table)
{
	if (table.negative)
		negative = table.negative->Copy();
	else
		negative = 0;

	if (table.positive)
		positive = table.positive->Copy();
	else
		positive = 0;
}

template <class Value>
omiIntTable<Value>& omiIntTable<Value>::operator=(const omiIntTable<Value>& table)
{
	if (negative)
	{
		delete negative;
		negative = 0;
	}

	if (table.negative)
	{
		negative = table.negative->Copy();
	}

	if (positive)
	{
		delete positive;
		positive = 0;
	}

	if (table.positive)
	{
		positive = table.positive->Copy();
	}

	return *this;
}

template <class Value>
omiUintTableBlock<Value>* omiIntTable<Value>::FindTableBlock(int tkey) const
{
	if (tkey < 0)
		return negative->FindTableBlock(-tkey);
	else
		return positive->FindTableBlock(tkey);
}

template <class Value>
omiIntTableIterator<Value>::omiIntTableIterator(const omiIntTable<Value>& table)
	:	numNegative(table.negative->Size()),
		totalNegative(table.negative->Size()),
		niter(*table.negative),
		piter(*table.positive),
		compar(0)
{

}

template <class Value>
omiIntTableIterator<Value>::omiIntTableIterator(const omiIntTable<Value>& table, int (*cmpFun)(const void*, const void*))
	:	numNegative(table.negative->Size()),
		totalNegative(table.negative->Size()),
		niter(*table.negative),
		piter(*table.positive),
		compar(cmpFun)
{

}

template <class Value>
void omiIntTableIterator<Value>::First()
{
	numNegative = totalNegative;
	niter.Last();
	piter.First();
}

template <class Value>
void omiIntTableIterator<Value>::Last()
{
	numNegative = 0;
	niter.First();
	piter.Last();
}
template <class Value>
void omiIntTableIterator<Value>::Next()
{
	if (numNegative)
	{
		--numNegative;
		niter.Previous();
	}
	else
	{
		piter.Next();
	}
}

template <class Value>
const Value& omiIntTableIterator<Value>::CurrentValue() const
{
	if (numNegative)
		return niter.CurrentValue();
	else
		return piter.CurrentValue();
}
template <class Value>
int omiIntTableIterator<Value>::CurrentKey() const
{
	if (numNegative)
		return -niter.CurrentKey();
	else
		return piter.CurrentKey();
}

template <class Value>
bool omiIntTableIterator<Value>::IsDone() const
{
	return (!numNegative) && piter.IsDone();
}

#endif