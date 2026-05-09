/*   -*- mode: c++ -*-   */
#ifndef aifStatic_h
#define aifStatic_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifStatic.h
//
// Description:  Class for printing the Static procedure
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kprCStaticStep.h>

// Forward declarations

// Class definition

class aifStatic : public akwKeyword
{
public:

    aifStatic(const kprCAnalysisStep&);
    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:

    const kprCStaticStep staticGeneral;
};

#endif /* aifStatic_h */