#ifndef FE_MdlFlatArray_h
#define FE_MdlFlatArray_h

template <class Type> class FEMdlFlatArray
{
public:
     FEMdlFlatArray(int length, int width = 1);
     FEMdlFlatArray();

     ~FEMdlFlatArray();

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
     // virtual FEMdlFlatArray<Type>* Copy() const;

private:
     FEMdlFlatArray(const FEMdlFlatArray<Type>& copy);
     FEMdlFlatArray<Type>& operator=(const FEMdlFlatArray<Type>& rhs);

     Type* ptr;
     int size;
     int width;
};

//
// SECTION: Inlines
//

template <class Type>
inline void
FEMdlFlatArray<Type>::SetWidth(int wth)
{
     width = wth;
}

template <class Type>
inline Type*
FEMdlFlatArray<Type>::GetPointer()
{
     return ptr;
}

template <class Type>
inline const Type*
FEMdlFlatArray<Type>::ConstGetPointer() const
{
     return ptr;
}

template <class Type>
inline int
FEMdlFlatArray<Type>::GetSize() const
{
     return size;
}

template <class Type>
inline int
FEMdlFlatArray<Type>::GetWidth() const
{
     return width;
}

template <class Type>
inline Type&
FEMdlFlatArray<Type>::Get(int rowIndex, int columnIndex)
{
     return ptr[rowIndex*width + columnIndex];
}

template <class Type>
inline Type
FEMdlFlatArray<Type>::ConstGet(int rowIndex, int columnIndex) const
{
     return ptr[rowIndex*width + columnIndex];
}

template <class Type>
inline Type*
FEMdlFlatArray<Type>::Get(int rowIndex)
{
     return ptr + rowIndex*width;
}

template <class Type>
inline const Type*
FEMdlFlatArray<Type>::ConstGet(int rowIndex) const
{
     return ptr + rowIndex*width;
}

#endif