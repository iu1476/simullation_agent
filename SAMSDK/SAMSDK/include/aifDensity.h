/*   -*- mode: c++ -*-   */
#ifndef aifDensity_h
#define aifDensity_h
///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifDensity
//
// Description: Input file generation class for aifDensity
//

// Includes

// Begin local includes

#include <akwKeyword.h>

#include <kmaCDensity.h>

// Forward Declarations

//class utl_Stream;
//class utl_Stream;

// Class Definition

class aifDensity : public akwKeyword
{
public:

	aifDensity(const kmaCDensity&);
	virtual akwKeyword* Copy() const;
	virtual void Write(QTextStream&) const;

private:

	const kmaCDensity v6Density;
};

#endif /* aifDensity_h */
