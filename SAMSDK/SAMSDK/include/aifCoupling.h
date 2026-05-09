/*   -*- mode: c++ -*-   */
#ifndef aifCoupling_h
#define aifCoupling_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: aifCoupling.h
//
// Description:
//

// Includes

// Begin local includes

#include <akwKeyword.h>
#include <QString>
#include <kcoCConstraint.h>

// Forward declarations
class akwModelInfo;
class kcoCCoupling;

// Class definition

class aifCoupling : public akwKeyword
{
public:

    aifCoupling(const QString& n, const kcoCCoupling&,
        const akwModelInfo&);

    aifCoupling(const QString& n, const QString& s,
        const QString& rp, double a,
        const akwModelInfo&);

    // Discrete fastener constructor
    aifCoupling(const QString& n, const kcoCCoupling&,
        const akwModelInfo&, uint refNodeNum,
        const QString& surfName);

    virtual void Write(QTextStream&) const;
    virtual akwKeyword* Copy() const;



private:
    const QString name; // 8, 1; 16, 2
    kcoCConstraintCOW couplingCOW; // 24, 3; 32, 4


    const QString surface; // 40, 5; 48, 6
    const QString refPoint; // 56, 7; 64, 8
    double influenceRadius; // 72, 9

    const akwModelInfo& modelInfo; // 96, 12

    // for discrete fastener coupling
    uint refNodeNumber; // 104, 26
    QString surfaceName; // 112, 14; 120, 15
};

#endif /* aifCoupling_h */