/*   -*- mode: c++ -*-   */
#ifndef aifKinematic_h
#define aifKinematic_h

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <kcoCConstraint.h>

// Forward declarations
class akwModelInfo;
class kcoCCoupling;

// Class definition

class aifKinematic: public akwKeyword
{
  public:

    aifKinematic(const kcoCCoupling&, const akwModelInfo &);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

  private:

    kcoCConstraintCOW couplingCOW;
    const akwModelInfo &modelInfo;
};

#endif /* aifKinematic_h */
