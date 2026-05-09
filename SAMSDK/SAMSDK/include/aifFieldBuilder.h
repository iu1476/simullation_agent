/* -*- mode: c++ -*- */
#ifndef aifFieldBuilder_h
#define aifFieldBuilder_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: aifFieldBuilder
//
// Description:  Builder component for converting fields
//

// Includes

// Forward declarations
class aifModelInfo;
class kpfCField;

// Begin local includes

#include <akwBuilderComponent.h>
#include <aifBlockHeader.h>
#include <aifFieldOpStatus.h>

// Class definition

class aifFieldBuilder: public akwBuilderComponent
{
public:
    aifFieldBuilder(aifModelInfo&);

    virtual void Build();
    virtual akwBuilderComponent* Copy() const;

private:
    void BuildWholeModelSet();
    void BuildFieldsHistory();
    void ConfigureOpStatus();
    void CreateFieldCard(
	const QString&,
	const kpfCField&,
	const QString& stepName,
        const int& maxTempSize,
        const int& maxFieldSize);

    void FieldCardDetails(
	const QString&,
	const kpfCField&,
	const QString& stepName,
        const int& maxTempSize,
        const int& maxFieldSize,
	const QString& loadCaseName,
	const float& scaleFactor=1.);

    int FindMaxGenFieldSizeInModel() const;
    int FindMaxTempSizeInModel() const;
    bool IsInitialStep(const QString &) const;
    bool WriteInEveryPropStep(const kpfCField& field) const;

    aifFieldOpStatus fieldOpStatus;
    aifBlockHeader fieldHeader;

};

#endif /* aifFieldBuilder_h */
