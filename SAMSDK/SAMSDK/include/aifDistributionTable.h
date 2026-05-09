#ifndef aifDistributionTable_h
#define aifDistributionTable_h
// Begin local includes
#include <akwKeyword.h>
#include <QString>
#include <kfdCDiscreteField.h>
#include <akwModelInfo.h>

class aifDistributionTable: public akwKeyword
{
public:
    aifDistributionTable( const kfdCDiscreteField&, const akwDiscreteField&,
                           const bool v6);

    virtual void Write(QTextStream& ) const;
    virtual akwKeyword* Copy() const;

private:
    const akwDiscreteField infoDF;
    kfdCDiscreteField discreteField;
    bool v6Format;
    void WriteParameters(QTextStream&) const;
};

#endif
