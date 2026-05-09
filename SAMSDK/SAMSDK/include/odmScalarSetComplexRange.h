#ifndef odmScalarSetComplexRange_h
#define odmScalarSetComplexRange_h

//
// SECTION: System includes
//

//
// Begin Local includes
//
#include <odmDataSetRange.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

/**
 *  Complex scalar data set range.
 */
static const int odm_REAL_COMP = 0;
static const int odm_IMAG_COMP = 1;

class odmScalarSetComplexRange : public odmDataSetRange
{
public:
    /// Constructor
    odmScalarSetComplexRange();

    /// Destructor
    virtual ~odmScalarSetComplexRange();

    /// Assignment operator
    virtual odmScalarSetComplexRange& operator=(const odmScalarSetComplexRange& rhs);

    /// Copy constructor
    odmScalarSetComplexRange(const odmScalarSetComplexRange& copy);

    // ========== MIN REAL VALUE ACCESSORS ==========
    int getMinRealPartInst() const { return getMinPartInst(odm_REAL_COMP); }
    int getMinRealElementClass() const { return getMinElementClass(odm_REAL_COMP); }
    int getMinRealElement() const { return getMinElement(odm_REAL_COMP); }
    int getMinRealPos() const { return getMinPos(odm_REAL_COMP); }
    float getMinReal() const { return getMin(odm_REAL_COMP); }

    // ========== MIN IMAGINARY VALUE ACCESSORS ==========
    int getMinImagPartInst() const { return getMinPartInst(odm_IMAG_COMP); }
    int getMinImagElementClass() const { return getMinElementClass(odm_IMAG_COMP); }
    int getMinImagElement() const { return getMinElement(odm_IMAG_COMP); }
    int getMinImagPos() const { return getMinPos(odm_IMAG_COMP); }
    float getMinImag() const { return getMin(odm_IMAG_COMP); }

    // ========== MAX REAL VALUES ACCESSORS ========== 
    int getMaxRealPartInst() const { return getMaxPartInst(odm_REAL_COMP); }
    int getMaxRealElementClass() const { return getMaxElementClass(odm_REAL_COMP); }
    int getMaxRealElement() const { return getMaxElement(odm_REAL_COMP); }
    int getMaxRealPos() const { return getMaxPos(odm_REAL_COMP); }
    float getMaxReal() const { return getMax(odm_REAL_COMP); }

    // ========== MAX IMAGINARY VALUES ACCESSORS ========== 
    int getMaxImagPartInst() const { return getMaxPartInst(odm_IMAG_COMP); }
    int getMaxImagElementClass() const { return getMaxElementClass(odm_IMAG_COMP); }
    int getMaxImagElement() const { return getMaxElement(odm_IMAG_COMP); }
    int getMaxImagPos() const { return getMaxPos(odm_IMAG_COMP); }
    float getMaxImag() const { return getMax(odm_IMAG_COMP); }
};

#endif // #ifndef ScalarSetComplexRange_h