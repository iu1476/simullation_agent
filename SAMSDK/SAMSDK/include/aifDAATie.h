/*   -*- mode: c++ -*-   */
#ifndef aifDAATie_h
#define aifDAATie_h

#include <float.h>

// Begin local includes
#include <akwKeyword.h>
#include <QString>
#include <kcoCConstraint.h>

// Forward declarations
class akwModelInfo;
class kcoCDAATie;

// Class definition
class aifDAATie: public akwKeyword
{
public:
    aifDAATie(const QString& n, const kcoCDAATie&, const akwModelInfo&);

    aifDAATie(const QString& n, const QString& ms, const QString& ss, double a,
            const akwModelInfo& );

    // for cyclic symmetry usage
    aifDAATie(const QString&, const QString&, const QString&,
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

#endif /* aifDAATie_h */
