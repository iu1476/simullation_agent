/*   -*- mode: c++ -*-   */
#ifndef aifLoadHeader_h
#define aifLoadHeader_h

//
// Description:  Converter for ** LOADS
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>
// Forward declarations

// Class definition

class aifLoadHeader : public akwKeyword
{
public:

	aifLoadHeader(QString _step);

	virtual void Write(QTextStream&) const;
	virtual akwKeyword* Copy() const;



private:

	// Print functions

	// Data members
	QString stepName;

};

#endif /* aifLoadHeader_h */
