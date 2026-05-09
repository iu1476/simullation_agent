#ifndef omiBlockedArray_h
#define omiBlockedArray_h

#include <qglobal.h>

template<class T>
class omiBlockedArray
{
protected:
    uint blockPointerInc; // 8, 2
    uint blockPointerSize; // 12, 3
    uint blockSize; // 16, 4
    uint blockOrder; // 20, 5
    uint blockModulus; // 24, 6
    T** blockPointers; // 32, 4
    void Realloc(uint size);
    void Clear();

private:
    void BlockInitialize(T*);
    void BlockCopy(T*, const T*);

public:
    omiBlockedArray(uint init_pointer_sz,
        uint block_order);

    omiBlockedArray(const omiBlockedArray<T>& blk_array);

    virtual ~omiBlockedArray();

    omiBlockedArray<T>& operator=(const omiBlockedArray<T>& blk_array);

    inline T* GetCell(uint index) const {
        uint offset = index >> blockOrder;
        T* block = offset < blockPointerSize ?
            blockPointers[offset] : 0;
        return (block != 0) ? &block[index & blockModulus] : 0;
    }

    void SetCell(uint index, const T& value);
    void DumpArray();
};

// declaration and instantiation macro's
#define OMIBLOCKEDARRAY_DECL(TYPE,NAME)\
typedef omiBlockedArray<TYPE> NAME;

#define OMIBLOCKEDARRAY_IMPL(TYPE)\
template class omiBlockedArray<TYPE>;

#endif // !S_BlockedArray_h

