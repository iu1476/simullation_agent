#ifndef mdlFlatArray_h
#define mdlFlatArray_h

// Begin local includes

template <class Type> class mdlFlatArray
{
public:
    mdlFlatArray(int length, int width = 1);
    mdlFlatArray();

    ~mdlFlatArray();

    void SetPtr(Type* ptr);
    void SetSize(int size);
    inline void SetWidth(int width);

    inline Type* GetPointer();
    inline const Type* ConstGetPointer() const;
    inline int GetSize() const;
    inline int GetWidth() const;

    inline Type& Get(int rowIndex, int columnIndex);
    inline Type ConstGet(int rowIndex, int columnIndex) const;
    inline Type* Get(int rowIndex);
    inline const Type* ConstGet(int rowIndex) const;

    // Needed to instantiate a cow
    virtual mdlFlatArray<Type>* Copy() const;

private:
    mdlFlatArray(const mdlFlatArray<Type>& copy);
    mdlFlatArray<Type>& operator=(const mdlFlatArray<Type>& rhs);

    Type* ptr; // 8, 1
    int size; // 16, 2
    int width; // 24, 3
};

//
// SECTION: Inlines
//

template <class Type>
inline void
mdlFlatArray<Type>::SetWidth(int wth)
{
    width = wth;
}

template <class Type>
inline Type*
mdlFlatArray<Type>::GetPointer()
{
    return ptr;
}

template <class Type>
inline const Type*
mdlFlatArray<Type>::ConstGetPointer() const
{
    return ptr;
}

template <class Type>
inline int
mdlFlatArray<Type>::GetSize() const
{
    return size;
}

template <class Type>
inline int
mdlFlatArray<Type>::GetWidth() const
{
    return width;
}

template <class Type>
inline Type&
mdlFlatArray<Type>::Get(int rowIndex, int columnIndex)
{
    return ptr[rowIndex * width + columnIndex];
}

template <class Type>
inline Type
mdlFlatArray<Type>::ConstGet(int rowIndex, int columnIndex) const
{
    return ptr[rowIndex * width + columnIndex];
}

template <class Type>
inline Type*
mdlFlatArray<Type>::Get(int rowIndex)
{
    return ptr + rowIndex * width;
}

template <class Type>
inline const Type*
mdlFlatArray<Type>::ConstGet(int rowIndex) const
{
    return ptr + rowIndex * width;
}

#endif