#ifndef odbMathName_h
#define odbMathName_h

// Begin local includes
#include <odbEnum.h>
#include <odbTypes.h>

// End local includes

class odbMathName 
{
public:
    odbMathName(const QString &lhs,
                 odbEnum::odbMathOperationEnum,
                 float);                            // "S + 2.0"
    odbMathName(float ,
                 odbEnum::odbMathOperationEnum,
                 const QString &lhs);            // "2.0 + S"
    odbMathName(odbEnum::odbMathOperationEnum,
                 const QString &lhs);            // "tan( T )"
    odbMathName(const QString &lhs,
                 odbEnum::odbMathOperationEnum,
                 const QString &rhs);            // " S + S "
    odbMathName(odbEnum::odbMathOperationEnum,
                 const QString &rhs,
                 float);                            // "power( T, 2.0 )"
    odbMathName(odbEnum::odbMathOperationEnum,
                 const QString &lhs,             
                 const QString &rhs);            // "power( T, T )"
    odbMathName(const QString &lhs,
                 odbEnum::odbInvariantEnum i);  // "S.MISES"
    odbMathName(const QString &lhs,
                 const QString &comp,          // "S.S11"
                 bool isFunc=false);              // "transformed( cSys )"
    odbMathName(const QString &op,  // "env( ('s1',.., s2'), MISES)"
                 const odbSequenceString& names,
                 const QString& op2 = QString() );
    odbMathName(odbEnum::odbMathOperationEnum); //  "+"
    odbMathName(odbEnum::odbInvariantEnum); // "MISES"
    odbMathName(odbEnum::odbDataTypeEnum); // "TENSOR_2D_SURFACE"

    operator QString() const;
    QString value() const;

private:
    QString Value;
};

#endif // odbMathName_h

