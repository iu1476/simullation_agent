#ifndef omiBlockBitVectorTraverse_h
#define omiBlockBitVectorTraverse_h

#include <omiBlkBitVect.h>

class omiBlkBitVectTrav
{
protected:
    int  blockCount;
    uint  blockSize;
    uint  blockOrder;
    uint  blockModulus;
    uint  blockBitCount;
    const uint** blockPointers;
    int  currentBlock;
    const uint* currentCell;
    const uint* lowBlockPicket;
    const uint* highBlockPicket;
    uint  currentBitMask;
    uint  currentIndex;
    void InitomiBlkBitVect();

public:
    omiBlkBitVectTrav(const omiBlkBitVect* reflist);

    omiBlkBitVectTrav(const omiBlkBitVectTrav& trav);

    virtual ~omiBlkBitVectTrav();

    bool First(uint& index);
    bool Last(uint& index);
    bool SetCurrent(uint& index, bool forward = true);

    bool Next(uint& index);
    bool Prev(uint& index);

    omiBlkBitVectTrav& operator=(const omiBlkBitVectTrav& trav);

    inline bool GetBit(uint index) const {
        uint mask = 1 << (index & 31);
        index >>= 5;
        uint offset = index >> blockOrder;
        const uint* block = offset < blockCount ?
            blockPointers[offset] : 0;
        return (block != 0) ? (bool)((block[index & blockModulus] & mask) != 0) : false;
    }

    inline uint Index() const { return currentIndex; }

    inline bool More() const { return (currentBlock < blockCount); }

    inline bool Current(uint& index) const {
        index = currentIndex;
        return More();
    }


    friend void SetBitTraverseData(const omiBlkBitVect* flist,
        omiBlkBitVectTrav* trav);
};

#endif // !S_BlockBitVectorTraverse_h
