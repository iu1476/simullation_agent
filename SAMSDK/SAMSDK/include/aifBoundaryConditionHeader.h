/*   -*- mode: c++ -*-   */
#ifndef aifBoundaryConditionHeader_h
#define aifBoundaryConditionHeader_h

//
// Description:  Converter for **BOUNDARY CONDITION
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>
// Forward declarations

// Class definition

class aifBoundaryConditionHeader : public akwKeyword
{
public:

	aifBoundaryConditionHeader(QString _stepName);

	virtual void Write(QTextStream&) const;
	virtual akwKeyword* Copy() const;



private:

	// Print functions

	// Data members

	QString stepName;
};

#endif /* aifBoundaryConditionHeader_h */
