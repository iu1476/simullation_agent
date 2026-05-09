#ifndef omuTable_h
#define omuTable_h

// Begin local includes

#include <omuTypes.h>

template <class T> class omuVarray;

typedef omuVarray<int> omuVarrayInt;

template<class T>
class omuTable
{

public:
    omuTable();
    omuTable(int initial_size, double grow_ratio = 2.0);
    ~omuTable();

    bool Get(int i, T* vp) const; // False iff no valid value found.
    bool Add(int i, T v);      // Fails iff index already has value.
    bool Set(int i, T v);      // Succeeds iff -- do --
    bool Remove(int i);            // Fails iff no valid value found.
    bool Exists(int i) const;   // Tells whether an entry exists.
    bool GetEntry(int n, int& i, T& v) const;
    bool GetEntries(int* np, int** ipp, T** vpp) const;
    // True iff non-empty.  You can pass
    // a null ipp to get just the number,
    // and a null vpp to get no values.
    void GetKeys(omuVarrayInt* out) const; // Get all the indexes.
    int Length(void) const;	   // Number of non-null entries.
    bool ClearAll();                 // False iff was empty to begin with.

    const T& operator[](int i) const; // Returns 0 if invalid.
    T& operator[](int i);      // Adds entry if necessary.

    void SetGrowthRatio(double gr) { growth_ratio = gr; } // Set growth ratio
    bool SetSize(int size_in);  // Grow the Varray to this size
    int InitialSize() const { return initial_size; }
    int Size() const { return size; }
    double GrowthRatio() const { return growth_ratio; }

    struct Entry
    {
        int index;
        T value;
    };

private:

    omuTable(const omuTable<T>&);    // Not implemented---illegal.
    omuTable<T>& operator=(const omuTable<T>&);    // Not implemented---illegal.

    bool Grow();
    bool InsertEntry(int pos, Entry e);
    bool RemoveEntry(int pos);
    bool FindEntry(int index, int* nump) const;

    static T voidvalue;           // Default value

    int initial_size;   // Initial size to be allocated, dafault 16, 0, 0
    double growth_ratio;   // Growth_Ratio, default 2.0, 8, 1

    int size; // 16, 4
    int length; // 20, 5
    Entry* table; // 24, 3

};

#endif /* omuTableDef_h */