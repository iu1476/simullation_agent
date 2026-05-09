/*   -*- mode: c++ -*-   */
#ifndef aifDDAM_h
#define aifDDAM_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifDDAM.h
//
// Description:  Class for printing the ExplicitDynamics procedure
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCDDAMStep.h>

// Forward declarations

// Class definition

class aifDDAM : public akwKeyword
{
public:

	aifDDAM(const kprCAnalysisStep&, QString name);


	virtual void Write(QTextStream&) const;
	virtual akwKeyword* Copy() const;

private:

	const kprCDDAMStep DDAM;
	QString stepName;
};

#endif /* aifDDAM_h */
