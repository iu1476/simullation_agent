// -*- Mode: C++ -*-
#ifndef clsStorageTypeId_T
#define clsStorageTypeId_T

#include <clsStorageTypeId.h>

template <class T>
int clsStorageType<T>::Id()
{
    int result = clsStorageType<T>::s_id;
    if (!clsStorageType<T>::s_id)
    {
        result = clsStorageTypeId::AllocateId();
        clsStorageType<T>::s_id = result;
    }
    return result;
}

#endif