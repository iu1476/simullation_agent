/* -*- mode: c++ -*- */
#ifndef omuBaseTable_h
#define omuBaseTable_h

//
// Includes
//

// Begin local includes
#include <qglobal.h>
#include <omuTypes.h>
#include <omuVarrayInt.h>

//
// Forward Declarations
//

class omuBaseTable;

template <class T> class omuVarray;

//
// Constants
//

//
// Class definition
//

class omuBaseTable
{

public:
    struct Entry
    {
        int  index_;
        omuPtr value_;
    };

    void setGrowthRatio(double gr) { growthRatio_ = gr; } // Set growth ratio
    bool setSize(int size_in);  // Grow the Varray to this size
    int size() const { return size_; }
    double growthRatio() const { return growthRatio_; }

protected:

    enum { DEF_TABLE_SIZE = 16 };

    // The constructor and destructor now don't do any allocation
    // or deallocation. Those duties are now handled by the
    // derived, typed tables. This is because when constructing a
    // table from a stream, one needs to be able to read the size_
    // and chunkSize_ first, and then allocate that size array.
    omuBaseTable()
        : length_(0), table_(0), size_(0), growthRatio_(2.0),
        chunkSize_(DEF_TABLE_SIZE), voidValue_(0)
    { }

    omuBaseTable(int isize, double gr = 2.0)
        : length_(0), size_(0), table_(0),
        chunkSize_(isize), voidValue_(0), growthRatio_(gr)
    { }

    // TODO: ownership issue. If the varray should call delete on
    // all the T*'s stored here, move this code to omu_ObjVarray,
    // and then call. Ask Sudheer.
    ~omuBaseTable()
    {
        if (table_)
        {
            free(table_);
            table_ = 0;
        }
        size_ = 0;
        length_ = 0;
    }

    bool get(int i, omuPtr* vp) const;
    bool add(int i, omuPtr v);
    bool set(int i, omuPtr v);
    bool remove(int i);

    bool exists(int i) const
    {
        int num = 0xFFFFFFFF;
        return findEntry(i, &num);
    }

    bool getEntry(int n, int& i, omuPtr& v) const;
    bool getEntries(int* np, int** ipp, omuPtr** vpp) const;

    void getKeys(omuVarrayInt* out) const;

    int length(void) const
    {
        return length_;
    }

    bool clearAll();

    // used by ReadData
    bool add(Entry&);

    // used by PrintData and WriteData
    const Entry* getEntry(int) const;

    // operators

    const omuPtr& operator[](int i) const;
    omuPtr& operator[](int i);

//
// data members. Not private because omu_BaseTable and 
// omu_ObjTable<T> are really one interface/implementation pair.
//  
    int      chunkSize_;    // Initial size, 0, 0
    double   growthRatio_;  // Grow by this factor every time., 8, 1
    omuPtr        voidValue_;                 // Default value, 16, 2
    int         size_;                      // currently allocated size, 24, 6
    int         length_;                    // num of entries in table, 28, 7
    Entry* table_;                    // table of entries, 32, 4

private:

    omuBaseTable(const omuBaseTable&);    // Not implemented---illegal.
    omuBaseTable&
        operator=(const omuBaseTable&);        // Not implemented---illegal.

    static bool find_entry(Entry* table,
        int min,
        int max,
        int index,
        int* answer);
    static bool find_entry_opt(Entry* table,
        int length,
        int index,
        int* answer);

    bool grow();
    bool insertEntry(int pos, Entry e);
    bool removeEntry(int pos);
    bool findEntry(int index, int* nump) const;
};

#endif  // #ifdef omu_BaseTable_h
