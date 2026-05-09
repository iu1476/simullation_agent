/* -*- mode: c++ -*- */

#ifndef omuBaseVarray_h
#define omuBaseVarray_h

//
// Forward Declarations
//

class omuBaseVarray;

//
// Includes
//
#include <assert.h>

// Begin local includes
#include <qglobal.h>
#include <omuTypes.h>

//
// Constants
//

//
// Class definition
//

// 
// Variable-length arrays of void*. Used as a base class by
// omu_ObjArray which adds a thin layer of typing (via templates)
// over this class.
//

class omuBaseVarray
{

public:

    void setGrowthRatio(double gr) { growthRatio_ = gr; } // Set growth ratio
    bool setSize(uint size_in);  // Grow the Varray to this size
    uint size() const { return size_; }
    double growthRatio() const { return growthRatio_; }

protected:

    enum { DEF_ARRAY_SIZE = 16 };

    // The constructor and destructor now don't do any allocation
    // or deallocation. Those duties are now handled by the
    // derived, typed tables. This is because when constructing a
    // table from a stream, one needs to be able to read the size_
    // and chunkSize_ first, and then allocate that size array.
    omuBaseVarray()
        : length_(0), data_(0), size_(0), growthRatio_(2.0),
        chunkSize_(DEF_ARRAY_SIZE), voidValue_(0)
    { }

    omuBaseVarray(uint initialSize, double gr = 2.0)
        : length_(0), size_(0), data_(0),
        chunkSize_(initialSize), voidValue_(0), growthRatio_(gr)
    { }

    // TODO: ownership issue. If the varray should call delete on
    // all the T*'s stored here, move this code to omu_ObjVarray,
    // and then call. Ask Sudhir.
    virtual ~omuBaseVarray()
    {
        free(data_); data_ = 0;
        size_ = length_ = 0;
    }

    omuPtr& operator[](uint i);              // Add if necessary
    const omuPtr& operator[](uint i) const  // Return voidvalue if invalid
    {
        assert(i < length_);
        return data_[i];
    }

    omuPtr pop();                    // Remove(Length-1) else voidvalue if empty

    bool get(uint i, omuPtr* vp) const;
    bool set(uint i, omuPtr v);
    bool add(omuPtr v);                       // Add one past end
    bool insert(uint i, omuPtr v);          // Subsequent elements shifted up
    bool remove(uint i, omuPtr* vp = 0);

    const uint& length() const               // 0 when empty
    {
        return length_;
    }

    void clearAll()                            // Length becomes 0
    {
        length_ = 0;
    }

    uint findFirst(const omuPtr& v) const;  // Return Length() on failure.
    uint findLast(const omuPtr& v) const;   // Return Length() on failure.

    omuPtr* getAll() const;          // Caller must delete array afterwards

//
// data members. Not private because omu_BaseVarray and
// omu_Varray<T> are really one interface/implementation pair.
//  
    uint      chunkSize_;    // Initial size
    double   growthRatio_;  // Grow by this factor every time.
    omuPtr  voidValue_;    // Add this value by default

    uint   length_;
    omuPtr* data_;
    uint   size_;

private:
    bool grow();

    // Copy constructor and assignment operator declared private.
    omuBaseVarray(const omuBaseVarray&);
    omuBaseVarray& operator=(const omuBaseVarray&);
};


#endif  // #ifdef omu_BaseVarray_h
