#ifndef hdfTypeTraits_h
#define hdfTypeTraits_h

#include <hdf5.h>

template <class T>
class hdfTypeTraits;

template <>
class hdfTypeTraits<int>
{
public:
	static hid_t getMemoryType() { return H5T_NATIVE_INT; }
};

template <>
class hdfTypeTraits<unsigned int>
{
public:
	static hid_t getMemoryType() { return H5T_NATIVE_UINT; }
};


template <>
class hdfTypeTraits<float>
{
public:
	static hid_t getMemoryType() { return H5T_NATIVE_FLOAT; }
};

template <>
class hdfTypeTraits<double>
{
public:
	static hid_t getMemoryType() { return H5T_NATIVE_DOUBLE; }
};

template <>
class hdfTypeTraits<bool>
{
public:
	static hid_t getMemoryType() { return H5T_NATIVE_UCHAR; }
};

#endif