#ifndef omuObjVarray_T
#define omuObjVarray_T

#include <omuObjVarray.h>

#include <cstring>
template <class T>
omuObjVarray<T>::omuObjVarray()
	:	omuBaseVarray()
{
	data_ = (omuPtr*)malloc(sizeof(omuPtr) * chunkSize_);
	size_ = chunkSize_;
	std::memset(data_, reinterpret_cast<int>(voidValue_), sizeof(omuPtr) * chunkSize_);
}

template <class T>
omuObjVarray<T>::omuObjVarray(uint initialSize, double gr)
	:	omuBaseVarray(initialSize, gr)

{
	data_ = (omuPtr*)malloc(sizeof(omuPtr) * chunkSize_);
	size_ = chunkSize_;
	std::memset(data_, reinterpret_cast<int>(voidValue_), sizeof(omuPtr) * chunkSize_);
}

#endif