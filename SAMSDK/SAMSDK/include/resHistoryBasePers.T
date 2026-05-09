#ifndef resHistoryBasePers_T
#define resHistoryBasePers_T

// Begin local includes
#include <resHistoryBase.h>
#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>

template <class T>
void* resHistoryBase<T>::Ctor(clsReadVisitor& rv)
{
    return 0;
}

template <class T>
resHistoryBase<T>::resHistoryBase(const clsReadVisitor& rv)
    :   resHistory(CLS_READ_BASE(rv)),
        data(CLS_READ_OBJ_I(rv, data)),
        width(CLS_READ_PRIM(rv, int, width)),
        m_ClsUid(rv.GetUid())
{
    if (width > 1)
        data.SetWidth(width);
}

template <class T>
void resHistoryBase<T>::DBWrite(const clsWriteVisitor& wv) const
{
    CLS_WRITE_CHECK(wv);
    CLS_WRITE_BASE(wv, resHistory);
    CLS_WRITE_OBJ_I(wv, data, data);
    CLS_WRITE_PRIM_I(wv, width);
}

#endif