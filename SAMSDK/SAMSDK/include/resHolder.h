#ifndef resHolder_h
#define resHolder_h

// Begin local includes
#include <mdlFlatArray.h>
#include <cowCOW.h>

template <class Type> class resHolder
{
public:
    resHolder(Type* ptr, int size, int numColumns);
    resHolder();
    resHolder(const resHolder<Type>& c);
    ~resHolder();

    inline Type& Get(int rowIndex, int columnIndex);
    inline Type* Get(int rowIndex);
    inline Type ConstGet(int rowIndex, int columnIndex) const;
    inline const Type* ConstGet(int rowIndex) const;

    resHolder<Type>& operator=(Type* ptr);
    resHolder<Type>& operator=(const resHolder<Type>& rhs);

    void SetNumComponents(int numComp);
    void SetSize(int size);

    inline int Size() const { return array.ConstGet().GetSize(); };
    inline int Width() const { return array.ConstGet().GetWidth(); };

    Type* GetPtr() const
    {
        mdlFlatArray<Type>& data = const_cast<mdlFlatArray<Type>&>(array.ConstGet());
        return data.GetPointer();
    };

    const Type* ConstGetPtr() const { return array.ConstGet().ConstGetPointer(); };

protected:
    cowCOW<mdlFlatArray<Type>, cowVirtual<mdlFlatArray<Type> > > array;

private:
};

//
// SECTION: Inlines
//

template <class Type>
inline Type& resHolder<Type>::Get(int rowIndex, int columnIndex)
{
    mdlFlatArray<Type>& data = const_cast<mdlFlatArray<Type>&>(array.ConstGet());
    return data.Get(rowIndex, columnIndex);
}

template <class Type>
inline Type* resHolder<Type>::Get(int rowIndex)
{
    mdlFlatArray<Type>& data = const_cast<mdlFlatArray<Type>&>(array.ConstGet());
    Type* ret = data.GetPointer() + rowIndex * data.GetWidth();
    return ret;
}

template <class Type>
inline Type resHolder<Type>::ConstGet(int rowIndex, int columnIndex) const
{
    return array.ConstGet().ConstGet(rowIndex, columnIndex);
}

template <class Type>
inline const Type* resHolder<Type>::ConstGet(int rowIndex) const
{
    const Type* ret = ConstGetPtr() + rowIndex * array.ConstGet().GetWidth();
    return ret;
}

//
// SECTION: MACROS
//
#define resHOLDER_DECL(TYPE,ALIAS) \
typedef resHolder<TYPE> ALIAS; \
typedef mdlFlatArray<TYPE> ALIAS ## FLATARRAY; \
COWCOW2_DECL(ALIAS ## FLATARRAY,cowVirtual);

#define resHOLDER_IMPL(TYPE,ALIAS) \
template class resHolder<TYPE>; \
template class mdlFlatArray<TYPE>; \
COWCOW2_IMPL(ALIAS ## FLATARRAY, cowVirtual);

#endif