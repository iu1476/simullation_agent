#ifndef odmTensor3dSetRange_h
#define odmTensor3dSetRange_h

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
 * Tensor data set range.
 */

class odmTensor3dSetRange : public odmDataSetRange
{
public:
	/// Constructor
	odmTensor3dSetRange();

	/// Destructor
	virtual ~odmTensor3dSetRange();

	/// Assignment operator
	virtual odmTensor3dSetRange& operator=(const odmTensor3dSetRange& rhs);

	/// Copy constructor
	odmTensor3dSetRange(const odmTensor3dSetRange& copy);

};

#endif // #ifndef odmTensor3dSetange_h