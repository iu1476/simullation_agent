#ifndef odpKDataSet_h
#define odpKDataSet_h

#include <odmDataSet.h>

class odpKScalarSet;

class odpKDataSet : public odmDataSet
{
public:
	odpKDataSet(
		odmDataTypeEnm dataSetType,
		int width,
		odmPositionEnm format,
		int size = 0,
		float initVal = shp_NotSuppliedReal32,
		resFieldCompletenessEnm completeness = res_FIELD_FULL,
		odmElementClassMap* emp = NULL
	);
	odpKDataSet(const odpKDataSet&);

	virtual ~odpKDataSet();

public:
	/// create a scalar set ready for output from this
	virtual odmDataSet* buildScalarSet(
		const odmVariable& variable,
		bool = false,
		bool = false
	) const;


	bool extractField(const odmFrame* frame,
		const odmVariable& variable,
		const odmInstance& inst,
		const resFieldFrame& fieldFrame,
		odpKScalarSet*& criticalPliesSet,
		bool freeBodySkipExtrap = false);

private:

	void extractFieldForEnvelope(
		const odmFrame* frame,
		const odmVariable& variable,
		const odmInstance& inst,
		const resFieldFrame& fieldFrame,
		const odiKElementClassListInElementDataShortcut& eClassListSC,
		bool extrapRequired,
		odpKScalarSet*& criticalPliesSet
	);

	void extractFieldForSection(
		const odmFrame* frame,
		const odmVariable& variable,
		const odmInstance& inst,
		const resFieldFrame& fieldFrame,
		const odiKElementClassListInElementDataShortcut& eClassListSC,
		bool extrapRequired
	);
	// todo
};

#endif