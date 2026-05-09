#ifndef FE_DdbFiled_h
#define FE_DdbFiled_h

#include <QString>
#include <QVector>

#include <FEDdbFieldDescription.h>

class FEDdbField
{
public:
    const FEDdbFieldDescription* ConstFieldDescription() const;
    FEDdbFieldDescription* FieldDescription();

    FEDdbField(FEDdbFieldDescription* fieldDescription);
    virtual ~FEDdbField();

    int Type() const;
    const QString& Variable() const;
    const QString& Description() const;
    const QVector<int>& Invariant() const;
    int NumInvariant() const;

protected:
    FEDdbFieldDescription* fieldDescription;
};

#endif