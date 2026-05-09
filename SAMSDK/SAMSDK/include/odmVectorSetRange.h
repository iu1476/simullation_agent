#ifndef odmVectorSetRange_h
#define odmVectorSetRange_h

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
class g3dXForm;

//
// SECTION: Class definition
//

/**
 *  Vector data set range.
 */

class odmVectorSetRange : public odmDataSetRange
{
public:
    /// Constructor
    odmVectorSetRange(int numComp);

    /// Destructor
    virtual ~odmVectorSetRange();

    /// Assignment operator
    virtual odmVectorSetRange& operator=(const odmVectorSetRange& rhs);

    /// Copy constructor
    odmVectorSetRange(const odmVectorSetRange& copy);

    /// In-place sweep of the bounds through a specified angle
    void sweep(float startAngle, float endAngle, int numSegment, const g3dXForm& instXForm);

    /// In-place extrude the bounds a specified distance
    void extrude(float extrudeDepth, float extrudeFraction, const g3dXForm& instXForm);

    /// In-place transform the bounds
    void transform(const g3dXForm& instXForm);

    bool isProcessed() const { return m_isProcessed; }

    void setProcessed(bool flag) { m_isProcessed = flag; }

private:
    bool m_isProcessed; // 96
};

#endif // #ifndef odmVectorSetange_h