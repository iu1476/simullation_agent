#ifndef odmTensor2dSetRange_h
#define odmTensor2dSetRange_h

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
 * Vector data set range.
 */

class odmTensor2dSetRange : public odmDataSetRange
{
public:
	/// Constructor
	odmTensor2dSetRange();

	/// Destructor
	virtual ~odmTensor2dSetRange();

	/// Assignment operator
	virtual odmTensor2dSetRange& operator=(const odmTensor2dSetRange& rhs);

	/// Copy constructor
	odmTensor2dSetRange(const odmTensor2dSetRange& copy);

};

#endif // #ifndef odmTensor2dSetRange_h