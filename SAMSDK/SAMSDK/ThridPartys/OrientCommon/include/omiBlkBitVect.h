#ifndef omiBlockedBitVector_h
#define omiBlockedBitVector_h

#include <omiBlockedArray.h>


class omiBlkBitVectTrav;

// generator for BitPerByte
//   int i, j, cnt;
//   for( i=0; i<256; i++ ) {
//      cnt = 0;
//      for( j=0; j<8; j++ ) if( i&(1<<j) ) cnt++;
//      printf( "%d, ", cnt );
//      if( (i&15) == 15 ) printf("\n");
//   }

//simple method to count the number of bits in a given int
// looks at each byte and does a table lookup based on the
// byte value
inline uint CountBits32(uint val)
{
    static const uint BitPerByte[256] = {
        0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4,
        1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
        1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
        2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
        1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
        2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
        2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
        3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
        1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
        2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
        2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
        3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
        2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
        3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
        3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
        4, 5, 5, 6, 5, 6, 6, 7, 5, 6, 6, 7, 6, 7, 7, 8 };

    uchar* ptr = (uchar*)&val;
    return (BitPerByte[*ptr] + BitPerByte[ptr[1]] +
        BitPerByte[ptr[2]] + BitPerByte[ptr[3]]);
}

class omiBlkBitVect : public omiBlockedArray<uint>
{
protected:
    uint bitCount;
    /// Scan all blocks and count the bits.  All bitless blocks are deleted.
    /// Bit count is set.
    void Recount(); //reset bitCount after a bulk operation

public:
    /// Default constructor
    omiBlkBitVect();
    /// Copy constructor
    omiBlkBitVect(const omiBlkBitVect& bvec);
    /// Destructor
    virtual ~omiBlkBitVect();
    /// Dump the contents of the vector. Useful for debugging.
    virtual void DumpList() const;
    /// Sets bit ON.  Increments bitCount if bit was not already ON.
    void SetBit(uint index);
    /// Sets specified bit OFF.  Decrements bitCount if bit was ON.
    void UnsetBit(uint index);
    /// Turn on a range of bits
    void SetFromTo(uint first, uint last);
    /// Removes all allocated bit blocks and sets bitCount to 0
    void Clear();
    /// Assignment operator
    omiBlkBitVect& operator=(const omiBlkBitVect& bvec);
    /// Bitwise Intersection of the input bit vector with this.
    omiBlkBitVect& operator&=(const omiBlkBitVect& bvec);
    /// Bitwise Union of the input bit vector with this.
    omiBlkBitVect& operator|=(const omiBlkBitVect& bvec);
    /// Bitwise subtraction of the input bit vector with this.
    omiBlkBitVect& operator-=(const omiBlkBitVect& bvec);
    /// Bitwise exclusive union of the input bit vector with this.
    omiBlkBitVect& operator^=(const omiBlkBitVect& bvec);
    /// Compare specified bit vector with this one.
    /// Returns 0 if they are identical, 
    ///         1 if this is 'greater than' input bit vector
    ///        -1 if this is 'less than' input bit vector
    int Compare(const omiBlkBitVect& bvec) const;

    /// Returns true if input bit vector is fully contained in this; false otherwise.
    bool Contains(const omiBlkBitVect& bvec) const;

    /// Bitwise Union of the input bit vector with this.
    inline omiBlkBitVect& operator+=(const omiBlkBitVect& bvec) {
        *this |= bvec; return *this;
    }
    /// Checks bit by bit for equality.
    bool operator==(const omiBlkBitVect& bvec) const;

    /// Returns true if the input bit vector is different from this bit vector.
    bool operator!=(const omiBlkBitVect& bvec) const {
        return !(*this == bvec);
    }
    /// Return true if the specified bit is set; false otherwise.
    bool operator[](uint index) const {
        return GetBit(index);
    }

    /// Return true if the specified bit is set; false otherwise.
    inline bool GetBit(uint index) const {
        uint* tmp = GetCell(index >> 5);
        uint cell = (tmp != 0) ? *tmp : 0;
        return ((cell & (1 << (index & 31))) != 0);
    }
    /// Return the total number of bits set.
    inline uint BitCount() const {
        return bitCount;
    }

    /// Set bits identified by input mask to a specific cell 
    inline void SetCellBits(uint index, uint mask) {
        uint* tmp = GetCell(index);
        uint cell = (tmp != 0) ? *tmp : 0;
        bitCount -= CountBits32(cell);
        bitCount += CountBits32(mask);
        SetCell(index, mask);
    }

    /// Add bits identified by input mask to a specific cell
    inline void AddCellBits(uint index, uint mask) {
        uint* tmp = GetCell(index);
        uint cell = (tmp != 0) ? *tmp : 0;
        bitCount -= CountBits32(cell);
        cell |= mask;
        bitCount += CountBits32(cell);
        SetCell(index, cell);
    }

    /// @nodoc
    friend void SetBitTraverseData(const omiBlkBitVect* flist, omiBlkBitVectTrav* trav);
};


#endif // !S_BlockedBitVector_h
