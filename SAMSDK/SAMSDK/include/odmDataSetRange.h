#ifndef odmDataSetRange_h
#define odmDataSetRange_h

//
// Begin Local includes
//
#include <nexAssert.h>

//
// SECTION: Class definition
//

class odmDataSetRange
{
    friend class odmDataSet;
    friend class odmModel;

public:

    /// Constructor
    odmDataSetRange(int numComp);

    /// Destructor
    virtual ~odmDataSetRange();

    /// Assignment operator
    virtual odmDataSetRange& operator=(const odmDataSetRange& rhs);

    /// Copy constructor
    odmDataSetRange(const odmDataSetRange& copy);

    /// Initialize the range to a constant value
    void setConstant(const float* val, int pos = -1, int partInst = -1, int item = -1, int ec = -1);

    /// Returns the width of the dataset range
    int getWidth() const { return m_width; }

    /// Set the bounds
    void setBounds(const odmDataSetRange& newBounds, int partInstIndex = -1);

    /// Reset members to range extents
    void reset();

    /// check validity
    bool isValid() const;

    // ========== MIN VALUE ACCESSORS ==========

    /// Populate array passed in with the minimum components values
    void getMinValues(float* array) const;

    /// Returns the part instance index of the minimum component value
    inline int getMinPartInst(int index = 0) const;

    /// Populate array passed in with the element classes containing the minimum component values
    /// Only valid for element based datasets, will populate array with -1 otherwise
    void getMinElementClassValues(int* array) const;


    /// Populate array passed in with the elements containing the minimum component values
    /// Only valid for element based datasets, will populate array with -1 otherwise 
    void getMinElementValues(int* array) const;

    /// Populate array passed in with the location index of the minimum component values
    /// Location index is the node ID for node based datasets
    /// Location index is the the element location (i.e. element node number, int pt ...) 
    /// for element based datasets
    void getMinPosValues(int* array) const;

    /// Returns the minimum component value
    inline float getMin(int index = 0) const;

    /// Returns the element classes containing the minimum component value
    /// Only valid for element based datasets, will return -1 otherwise
    inline int getMinElementClass(int index = 0) const;

    /// Returns the element containing the minimum component value
    /// Only valid for element based datasets, will return -1 otherwise 
    inline int getMinElement(int index = 0) const;

    /// Returns the location index of the minimum component value
    /// Location index is the node ID for node based datasets
    /// Location index is the the element location (i.e. element node number, int pt ...) 
    /// for element based datasets
    inline int getMinPos(int index = 0) const;


    // ========== MAX VALUES ACCESSORS ========== 

    /// Populate array passed in with the maximum values
    void getMaxValues(float* array) const;

    /// Populate array passed in with the element classes containing the maximum component values
    /// Only valid for element based datasets, will populate array with -1 otherwise
    void getMaxElementClassValues(int* array) const;

    /// Populate array passed in with the elements containing the maximum component values
    /// Only valid for element based datasets, will populate array with -1 otherwise 
    void getMaxElementValues(int* array) const;

    /// Populate array passed in with the location index of the maximum component values
    /// Location index is the node ID for node based datasets
    /// Location index is the the element location (i.e. element node number, int pt ...) 
    /// for element based datasets
    void getMaxPosValues(int* array) const;

    /// Returns the maximum component value
    inline float getMax(int index = 0) const;

    /// Returns the element classes containing the maximum component value
    /// Only valid for element based datasets, will return -1 otherwise
    inline int getMaxElementClass(int index = 0) const;

    /// Returns the element containing the maximum component value
    /// Only valid for element based datasets, will return -1 otherwise 
    inline int getMaxElement(int index = 0) const;

    /// Returns the location index of the minimum component value
    /// Location index is the node ID for for node based datasets
    /// Location index is the the element location (i.e. element node number, int pt ...) 
    /// for element based datasets
    inline int getMaxPos(int index = 0) const;

    /// Returns the part instance index of the maximum component value
    inline int getMaxPartInst(int index = 0) const;


    // ========== MIN VALUE MUTATORS ==========

    /// Set the minimum component value
    void setMin(int index, float v);

    /// Set the index of the minimum component value
    void setMinPos(int index, int pos);

    /// Set the part instance index of the minimum component value
    void setMinPartInst(int index, int instIndex);

    /// Set the element class index of the minimum component value
    void setMinElementClass(int index, int ec);

    /// Set the element index of the minimum component value
    void setMinElement(int index, int element);

    /// Set the minimum values
    void setMinValues(const float* array);

    /// Set the indices of the minimum component value
    void setMinPosValues(const int* array);

    /// Set the element class indices of the minimum component value
    void setMinElementClassValues(const int* array);

    /// Set the element indices of the minimum component value
    void setMinElementValues(const int* array);


    // ========== Max VALUE MUTATORS ==========

    /// Set the maximum component value
    void setMax(int index, float v);

    /// Set the index of the maximum component value
    void setMaxPos(int index, int pos);

    /// Set the part instance index of the minimum component value
    void setMaxPartInst(int index, int instIndex);

    /// Set the element class index of the maximum component value
    void setMaxElementClass(int index, int ec);

    /// Set the element index of the maximum component value
    void setMaxElement(int index, int element);

    /// Set the maximum values
    void setMaxValues(const float* array);

    /// Set the indices of the maximum component value
    void setMaxPosValues(const int* array);

    /// Set the element class indices of the maximum component value
    void setMaxElementClassValues(const int* array);

    /// Set the element indices of the maximum component value
    void setMaxElementValues(const int* array);

protected:
    int m_width; // 8, 2

    float* m_min; // 16, 2
    int* m_minPartInst; // 24, 3


    // For nodal region dataset  m_minEClass == element class index
    // For element based dataset m_minEClass == element class index
    // For nodal dataset         m_minEClass == -1
    int* m_minEClass; // 32, 4

    // For nodal region dataset  m_minElement == element
    // For element based dataset m_minElement == element
    // For nodal dataset         m_minElement == -1
    int* m_minElement; // 40, 5

    // For nodal region dataset  m_minPos == element node
    // For element based dataset m_minPos == element loc
    // For nodal dataset         m_minPos == node
    int* m_minPos; // 48, 6

    float* m_max; // 56, 7
    int* m_maxPartInst; // 64, 8

    // See m_minEClass for description
    int* m_maxEClass; // 72, 9

    // See m_minElement for description
    int* m_maxElement; // 80, 10

    // See m_minPos for description
    int* m_maxPos; // 88, 11
};


float odmDataSetRange::getMin(int index) const
{
    nexAssert(index >= 0 && index < m_width);
    return m_min[index];
}


float odmDataSetRange::getMax(int index) const
{
    nexAssert(index >= 0 && index < m_width);
    return m_max[index];
}


int odmDataSetRange::getMinElementClass(int index) const
{
    nexAssert(index >= 0 && index < m_width);
    return m_minEClass[index];
}


int odmDataSetRange::getMaxElementClass(int index) const
{
    nexAssert(index >= 0 && index < m_width);
    return m_maxEClass[index];
}


int odmDataSetRange::getMinElement(int index) const
{
    nexAssert(index >= 0 && index < m_width);
    return m_minElement[index];
}


int odmDataSetRange::getMaxElement(int index) const
{
    nexAssert(index >= 0 && index < m_width);
    return m_maxElement[index];
}


int odmDataSetRange::getMinPos(int index) const
{
    nexAssert(index >= 0 && index < m_width);
    return m_minPos[index];
}

int odmDataSetRange::getMinPartInst(int index) const
{
    nexAssert(index >= 0 && index < m_width);
    return m_minPartInst[index];
}


int odmDataSetRange::getMaxPos(int index) const
{
    nexAssert(index >= 0 && index < m_width);
    return m_maxPos[index];
}


int odmDataSetRange::getMaxPartInst(int index) const
{
    nexAssert(index >= 0 && index < m_width);
    return m_maxPartInst[index];
}

#endif // #ifndef odmDataSetRange_h