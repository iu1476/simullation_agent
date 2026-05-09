/*   -*- mode: c++ -*-   */
#ifndef aifDistributing_h
#define aifDistributing_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifDistributing.h
//
// Description:
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kcoCConstraint.h>

// Forward declarations
class aifModelInfo;
class kcoCCoupling;

// Class definition

class aifDistributing : public akwKeyword
{
public:

    aifDistributing(const kcoCCoupling&);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;



private:
    kcoCConstraintCOW couplingCOW;
};

#endif /* aifDistributing_h */