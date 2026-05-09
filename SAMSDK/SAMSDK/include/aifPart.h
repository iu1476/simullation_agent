/*   -*- mode: c++ -*-   */
#ifndef aifPart_h
#define aifPart_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifPart.h
//
// Description:  Class for printing the *Part option
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>

// Forward declarations

// Class definition

class aifPart : public akwKeyword
{
public:

    aifPart(const QString& partName,const bool isAcoustics);
    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:

    const QString name;
	const bool isAcoustics;

};

#endif /* aifPart_h */