#ifndef odmValues_h
#define odmValues_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <odiCOdmEnum.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//


class odmValues
{

public:

    /// Constructors
    odmValues(odmDataTypeEnm dataType);

    /// Destructor
    ~odmValues();

    /// Clear the values
    void clear() { setNumItems(0); }

    /// Returns number of items
    int numItems() const { return m_numItems; }

    /// Returns number of allocated items
    int size() const { return m_numAlloc; }

    /// Returns data width
    int width() { return m_width; }

    /// Returns an item
    const float* getValue(int item) const;

    /// Returns an item location
    const int getLoc(int item) const;

    /// Returns an item
    const float* operator[](int indx) const { return getValue(indx); }

    /// Set the values
    void setValueAndLoc(int item, const float* val, int loc);

    /// Set size and alloc
    void setNumAlloc(int num);

    /// Set the number of items
    void setNumItems(int num) { m_numItems = num; }

private:

    /// Undefined copy constructor
    odmValues(const odmValues& copy);

    /// Undefined assignment operator
    odmValues& operator=(const odmValues& rhs);


private:
    int m_numAlloc; // 0, 0
    int m_numItems; // 4, 1
    int m_width; // 8, 2
    int* m_locations; // 16, 2
    float* m_values; // 24, 3
};


#endif // #ifndef odmValues_h
