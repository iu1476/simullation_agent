#ifndef odmQuaternionSetRange_h
#define odmQuaternionSetRange_h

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
 *  Quaternion data set range.
 */

class odmQuaternionSetRange : public odmDataSetRange
{
public:
    /// Constructor
    odmQuaternionSetRange();

    /// Destructor
    virtual ~odmQuaternionSetRange();

    /// Assignment operator
    virtual odmQuaternionSetRange& operator=(const odmQuaternionSetRange& rhs);

    /// Copy constructor
    odmQuaternionSetRange(const odmQuaternionSetRange& copy);

};

#endif // #ifndef odmQuaternionSetange_h
