#ifndef omuObjTable_T
#define omuObjTable_T

#include <omuObjTable.h>

#include <cstring>
template <class T>
omuObjTable<T>::omuObjTable()
	: omuBaseTable()
{
	table_ = (Entry*)malloc(sizeof(Entry) * chunkSize_);
	size_ = chunkSize_;
	std::memset(table_, reinterpret_cast<int>(voidValue_), sizeof(Entry) * chunkSize_);
}

template <class T>
omuObjTable<T>::omuObjTable(int initialSize, double gr)
	: omuBaseTable(initialSize, gr)
{
	table_ = (Entry*)malloc(sizeof(Entry) * initialSize);
	size_ = chunkSize_;
	std::memset(table_, reinterpret_cast<int>(voidValue_), sizeof(Entry) * initialSize);
}
#endif