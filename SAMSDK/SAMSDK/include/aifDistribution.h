/* -*- mode: c++ -*- */
#ifndef aifDistribution_h
#define aifDistribution_h
// Includes
// Begin local includes
#include <akwKeyword.h>
#include <QString>
#include <kfdCDiscreteField.h>
#include <akwModelInfo.h>

// Forward declarations

class aifDistribution: public akwKeyword
{
public:
    aifDistribution( const kfdCDiscreteField&, const akwDiscreteField&,
                      akwModelInfo &mi, const bool atAssemblyLevel);

    virtual void Write( QTextStream& ) const;
    virtual akwKeyword* Copy() const;

private:
    const akwDiscreteField infoDF;
	kfdCDiscreteField discreteField;
    
	akwModelInfo &modelInfo;
    bool atAssemblyLevel;
};

#endif
