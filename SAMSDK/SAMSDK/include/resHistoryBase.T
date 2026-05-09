#ifndef resHistoryBase_T
#define resHistoryBase_T
// Begin local includes
#include <resHistoryBase.h>

template <class T>
resHistoryBase<T>::resHistoryBase(
    const resHistoryClockShortcut& clock,
    resOutputPositionEnm type,
    const resVariableDescriptionCOW desc
)
    :   resHistory(clock, type, desc),
        data(), 
        width(1),
        m_ClsUid(clsUid::AllocateUid())
{

}

template <class T>
resHistoryBase<T>::resHistoryBase()
    :   resHistory(),
        data(),
        width(1),
        m_ClsUid(clsUid::AllocateUid())
{

}

template <class T>
resHistoryBase<T>::~resHistoryBase()
{

}

template <class T>
int resHistoryBase<T>::GetNumValues() const
{
    return data.Size() / width;
}

template <class T>
void resHistoryBase<T>::AppendData(T entry, ddrDdbContainer& ddbCont)
{
    data.AppendBlock(&entry, 1);
    clock.Get(ddbCont).IncrementClockCount();
}

template <class T>
void resHistoryBase<T>::AppendDataSeq(T entry, ddrDdbContainer& ddbCont)
{
    data.Append(entry);
    clock.Get(ddbCont).IncrementClockCount();
}

template <class T>
void resHistoryBase<T>::AppendData(const T* values, int size)
{
    data.AppendBlock(values, size);
}

template <class T>
T& resHistoryBase<T>::Value(int row, int column)
{
    return data.Get(row, column);
}

template <class T>
T resHistoryBase<T>::ConstValue(int row, int column) const
{
    return data.ConstGet(row, column);
}

template <class T>
cls2dArrayPrim<T>& resHistoryBase<T>::GetDataArray()
{
    return data;
}

template <class T>
const cls2dArrayPrim<T>& resHistoryBase<T>::ConstGetDataArray() const
{
    return data;
}


template <class T>
resHistory* resHistoryBase<T>::Copy() const
{
    return 0;
}

template <class T>
void resHistoryBase<T>::SetDataArray(cls2dArrayPrim<T> dt)
{
    data = dt;
}

template <class T>
void resHistoryBase<T>::SetPair(resPairEnm p) 
{
    if (!isPair)
        width *= 2;

    isPair = p;
}

template <class T>
void resHistoryBase<T>::SetWidth(int w) 
{
    width = w;
}

#endif