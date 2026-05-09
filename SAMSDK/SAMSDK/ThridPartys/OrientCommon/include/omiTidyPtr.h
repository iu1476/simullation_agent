#ifndef omiTidyPtr_h
#define omiTidyPtr_h


// Begin local includes
// End local includes

template <typename T> class omiTidyPtrObjectInline
{
public:
    static inline void Delete(T* p) { delete p; };
};

template <typename T>
class omiTidyPtrObjectOutline
{
public:
    static void Delete(T* p);
};

template <typename T>
class omiTidyPtrArrayInline
{
public:
    static inline void Delete(T* p)
    {
        delete[] p;
    };
};

template <typename T>
class omiTidyPtrArrayOutline
{
public:
    static void Delete(T* p);
};

class omiTidyPtrFreeOutline
{
public:
    static void Delete(void* p);
};

template <typename T, typename P>
class omiTidyPtr
{
private:
    T* m_P;

public:
    omiTidyPtr() : m_P(0) {};
    explicit omiTidyPtr(T* p) : m_P(p) {};
    omiTidyPtr(omiTidyPtr<T, P>& t) : m_P(t.HandOver()) {};

    ~omiTidyPtr() { P::Delete(m_P); };

    void NewValue(T* p)
    {
        if (p == m_P)
            return;
        P::Delete(m_P);
        m_P = p;
    };

    T* HandOver()
    {
        T* p = m_P;
        m_P = 0;
        return p;
    };

    omiTidyPtr& operator=(omiTidyPtr<T, P>& t)
    {
        NewValue(t.HandOver());
        return *this;
    };

    omiTidyPtr& operator=(T* p)
    {
        NewValue(p);
        return *this;
    }

    T& operator*() const { return *m_P; };
    T* operator->() const { return m_P; };
    T* Get() const { return m_P; };
};

// Pointer to standard object with the destructor called in a separate file.
#define OMI_TIDY_PTR_DECL(TYPE) typedef omiTidyPtr<TYPE, omiTidyPtrObjectOutline<TYPE> > TYPE ## TP;
#define OMI_TIDY_PTR_IMPL(TYPE) template class omiTidyPtrObjectOutline<TYPE>;

// Pointer to standard object with the destructor called in-line.
//   For use in variable declaration
#define OMI_TIDY_PTR_OBJECT_INL(TYPE) omiTidyPtr<TYPE, omiTidyPtrObjectInline<TYPE> >
//   Typedef declaration
#define OMI_TIDY_PTR_OBJECT_INL_DECL(TYPE) typedef OMI_TIDY_PTR_OBJECT_INL(TYPE) TYPE ## TP;

// Array pointer with the destructor called in a separate file.
#define OMI_TIDY_PTR_ARRAY_OUT_DECL(TYPE) typedef omiTidyPtr<TYPE, omiTidyPtrArrayOutline<TYPE> > TYPE ## TP;
#define OMI_TIDY_PTR_ARRAY_OUT_IMPL(TYPE) template class omiTidyPtrArrayOutline<TYPE>;

// Pointer to array with the destructor called in-line.
//   For use in variable declaration
#define OMI_TIDY_PTR_ARRAY_INL(TYPE) omiTidyPtr<TYPE, omiTidyPtrArrayInline<TYPE> >
//   Typedef declaration
#define OMI_TIDY_PTR_ARRAY_INL_DECL(TYPE) typedef OMI_TIDY_PTR_ARRAY_INL(TYPE) TYPE ## TP;

// Pointer to memory block allocated with mem_Malloc(), with mem_Free() called in separate file.
#define OMI_TIDY_PTR_FREE_OUT_DECL(TYPE) typedef omiTidyPtr<TYPE, omiTidyPtrFreeOutline> TYPE ## TP;

#endif