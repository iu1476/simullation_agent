#ifndef romBarnObjPtr_h
#define romBarnObjPtr_h

// Begin local includes

// End local includes

///////////////////////////////////////////////////////////////////////////////

class romBarnObjPtr
{
public:
    romBarnObjPtr(const void* ptr) : m_Ptr(ptr) {};

    inline bool operator==(const romBarnObjPtr& rhs) const { return rhs.m_Ptr == m_Ptr; };
    inline bool operator!=(const romBarnObjPtr& rhs) const { return !operator==(rhs); };
    inline bool operator<(const romBarnObjPtr& rhs) const { return m_Ptr < rhs.m_Ptr; };
    inline bool operator>(const romBarnObjPtr& rhs) const { return m_Ptr > rhs.m_Ptr; };

    enum { KeySize = sizeof(int*) / sizeof(int) };

private:
    friend void GetKey(unsigned int* buffer, const romBarnObjPtr& key);

    const void* m_Ptr;

    romBarnObjPtr();
};

///////////////////////////////////////////////////////////////////////////////

inline void GetKey(unsigned int* buffer, const romBarnObjPtr& key)
{
    union { const void* p; unsigned int i[romBarnObjPtr::KeySize]; } u;
    u.p = key.m_Ptr;
    for (int j = 0; j < romBarnObjPtr::KeySize; j++)
        buffer[j] = u.i[j];
};

#endif