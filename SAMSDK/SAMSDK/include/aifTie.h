/*   -*- mode: c++ -*-   */
#ifndef aifTie_h
#define aifTie_h

#include <float.h>

// Begin local includes
#include <akwKeyword.h>
#include <QString>
#include <kcoCConstraint.h>

// Forward declarations
class akwModelInfo;
class kcoCTie;

// Class definition
class aifTie: public akwKeyword
{
public:
    aifTie(const QString& n, const kcoCTie&, const akwModelInfo&);

    aifTie(const QString& n, const QString& ms, const QString& ss, double a,
            const akwModelInfo& );

    // for cyclic symmetry usage
    aifTie(const QString&, const QString&, const QString&,
            const akwModelInfo&, const bool includeAdjustment, const double tol=DBL_MAX);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;

private:
    const QString name;
    kcoCConstraintCOW tieCOW;

    const QString master;
    const QString slave;
    double positionTolerance;

    const akwModelInfo& modelInfo;
    bool m_bCyclicSymmetry, includeAdjustment;
};

#endif /* aifTie_h */
