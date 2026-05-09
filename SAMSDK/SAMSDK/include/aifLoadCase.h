/*   -*- mode: c++ -*-   */
#ifndef aifLoadCase_h
#define aifLoadCase_h

//
// Description:  Converter for *Load Case
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>
// Forward declarations

// Class definition

class aifLoadCase : public akwKeyword
{
public:

	aifLoadCase(QString name);

	virtual void Write(QTextStream&) const;
	virtual akwKeyword* Copy() const;



private:

	// Print functions

	// Data members

	QString loadCaseName;
	QString loadType;
};

#endif /* aif_LoadCase_h */
