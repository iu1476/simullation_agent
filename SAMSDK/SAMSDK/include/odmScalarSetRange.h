#ifndef odmScalarSetRange_h
#define odmScalarSetRange_h

//
// Begin Local includes
//
#include <odmDataSetRange.h>

class odmScalarSetRange : public odmDataSetRange
{
public:
	/// Constructor
	odmScalarSetRange();

	/// Destructor
	virtual ~odmScalarSetRange();

	/// Assignment operator
	virtual odmScalarSetRange& operator=(const odmScalarSetRange& rhs);

	/// Copy constructor
	odmScalarSetRange(const odmScalarSetRange& copy);

};

#endif // #ifndef odmScalarSetange_h