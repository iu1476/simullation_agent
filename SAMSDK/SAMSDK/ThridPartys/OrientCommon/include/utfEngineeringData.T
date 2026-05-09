#ifndef utfEngineeringData_T
#define utfEngineeringData_T

#include <utfEngineeringData.h>

template <class T>
utfEngineeringData<T>::utfEngineeringData(
    resDataTypeEnm type,
    const cowList<T>& data,
    const bool engineeringTensor
)
    :   Type(type),
        DataLen(data.Length()),
        m_copy(true),
        engineeringTensor(engineeringTensor)
{
    if (data.Length())
    {
        Data = (T*)malloc(sizeof(T) * data.Length());
        for (int i = 0; i < data.Length(); ++i)
            Data[i] = data.ConstGet(i);
    }
    else
    {
        Data = 0;
    }
}

template <class T>
utfEngineeringData<T>::utfEngineeringData(
    resDataTypeEnm type,
    const T* data,
    int numData,
    const bool engineeringTensor
)
    :   Type(type),
        Data(data),
        DataLen(numData),
        m_copy(true),
        engineeringTensor(engineeringTensor)
{
    if (numData)
    {
        Data = (T*)malloc(sizeof(T) * numData);
        memcpy(Data, data, sizeof(T) * numData);
    }
    else
    {
        Data = 0;
    }
}


template <class T>
utfEngineeringData<T>::utfEngineeringData(
    resDataTypeEnm type,
    T* data,
    int numData,
    const bool engineeringTensor
)
    :   Type(type),
        Data(data),
        DataLen(numData),
        m_copy(false),
        engineeringTensor(engineeringTensor)
{
    // do nothing
}

template <class T>
utfEngineeringData<T>::utfEngineeringData(resDataTypeEnm type,
    int numData,
    const bool engineeringTensor
)
    :   Type(type),
        DataLen(numData),
        m_copy(true),
        engineeringTensor(engineeringTensor)
{
    if (numData)
        Data = (T*)malloc(sizeof(T) * numData);
    else
        Data = 0;
}

template <class T>
utfEngineeringData<T>::utfEngineeringData(const utfEngineeringData<T>& copy)
    :   Type(copy.Type),
        DataLen(copy.DataLen),
        m_copy(true),
        engineeringTensor(copy.engineeringTensor)
{
    if (copy.DataLen)
    {
        Data = (T*)malloc(sizeof(T) * DataLen);
        memcpy(Data, copy.Data, DataLen);
    }
    else
    {
        Data = 0;
    }

}
template <class T>
utfEngineeringData<T>& utfEngineeringData<T>::operator=(const utfEngineeringData<T>& copy)
{
    if (this == copy)
        return *this;
    
    m_copy = true;
    engineeringTensor = copy.engineeringTensor;

    if (Data)
        free(Data);

    DataLen = copy.DataLen;
    
    if (DataLen)
    {
        Data = (T*)malloc(sizeof(T) * DataLen);
        memcpy(Data, copy.Data, DataLen);
    }
    else
    {
        Data = 0;
    }

    return *this;
}


template <class T>
utfEngineeringData<T>::~utfEngineeringData()
{
    if (m_copy)
    {
        if (Data)
            free(Data);
    }
}

#endif