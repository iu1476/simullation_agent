/* -*- mode: c++ -*- */
#ifndef odpCResultOptionsCTX_h
#define odpCResultOptionsCTX_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <odpCEnums.h>
#include <odiCEnums.h>
#include <utfResEnum.h>
#include <odiCOdmEnum.h>

//
// SECTION: Forward declarations
//
class QString;

//
// SECTION: odpCResultOptionsCTX class definition
//

class odpCResultOptionsCTX
{
public:
	odpCResultOptionsCTX();
	odpCResultOptionsCTX(const odpCResultOptionsCTX&);
	~odpCResultOptionsCTX();

	// Operators
	const odpCResultOptionsCTX& operator=(const odpCResultOptionsCTX&);
	bool operator==(const odpCResultOptionsCTX&) const;
	bool operator!=(const odpCResultOptionsCTX&) const;

	// Build command based on differences with newCTX
	QString BuildCmd(const odpCResultOptionsCTX& newCTX) const;

	// Get methods
	odpCQuantityToPlotEnm QuantityToPlot() const { return m_quantityToPlot; }
	bool Average() const { return m_average; }
	bool AverageDisplayedOnly() const { return m_averageDisplayedOnly; }
	float AverageCriteria() const { return m_averageCriteria; }
	odmComputationMethodEnm ComputationMethod() const { return m_computationMethod; }
	shpExtrapolationMethodEnm ExtrapolationMethod() const { return m_extrapolationMethod; }
	odmAveragingRegionsEnm AveragingRegionType() const { return m_regionBoundaries; }
	resComplexDisplayEnm NumericForm() const { return m_numericForm; }
	float ComplexAngle() const { return m_complexAngle; }
	resSectionResultsEnm SectionResults() const { return m_sectionResults; }
	odmEnvelopeOperatorEnm EnvelopeOperator() const { return m_envelopeOperator; }
	odmEnvelopeDataLocationEnm EnvelopeDataLocation() const { return m_envelopeDataLocation; }
	odmPlyResultLocationEnm PlyResultLocation() const { return m_plyResultLocation; }
	odmSectionPointSchemeEnm SectionPointScheme() const { return m_sectionPointScheme; }
	odiCTransformTypeEnm TransformType() const { return m_xformType; }
	bool RigidXformPrimary() const { return m_rigidXformPrimary; }
	bool RigidXformDeformed() const { return m_rigidXformDeformed; }
	bool XformOnDeformed() const { return m_xformOnDeformed; }
	QString DatumName() const { return m_datumName; }
	bool AverageAcrossRegions() const { return !m_useRegions; }
	bool UseRegions() const { return m_useRegions; }
	bool IncludeFeatureBounds() const { return m_includeFeatureBounds; }
	const cowListString& UserRegionDefinition() const { return m_userRegionDefintion; }
	odmAveragingRegionsEnm AvgRgnTypForVariable() const
	{
		return m_useRegions ? m_regionBoundaries : odm_NO_REGION_BOUNDARIES;
	}

	// Set methods
	void SetQuantityToPlot(const odpCQuantityToPlotEnm value) { m_quantityToPlot = value; }
	void SetAverage(bool value) { m_average = value; }
	void SetAverageDisplayedOnly(bool value) { m_averageDisplayedOnly = value; }
	void SetAverageCriteria(const float value) { m_averageCriteria = value; }
	void SetAveragingRegionType(const odmAveragingRegionsEnm value) { m_regionBoundaries = value; }
	void SetComputationMethod(const odmComputationMethodEnm value) { m_computationMethod = value; }
	void SetExtrapolationMethod(const shpExtrapolationMethodEnm value) { m_extrapolationMethod = value; }
	void SetNumericForm(const resComplexDisplayEnm value) { m_numericForm = value; }
	void SetComplexAngle(const float value) { m_complexAngle = value; }
	void SetSectionResults(resSectionResultsEnm value) { m_sectionResults = value; }
	void SetEnvelopeOperator(odmEnvelopeOperatorEnm value) { m_envelopeOperator = value; }
	void SetEnvelopeDataLocation(odmEnvelopeDataLocationEnm value) { m_envelopeDataLocation = value; }
	void SetPlyResultLocation(odmPlyResultLocationEnm value) { m_plyResultLocation = value; }
	void SetSectionPointScheme(odmSectionPointSchemeEnm value) { m_sectionPointScheme = value; }
	void SetTransformType(const odiCTransformTypeEnm value) { m_xformType = value; }
	void SetRigidXformPrimary(bool value) { m_rigidXformPrimary = value; }
	void SetRigidXformDeformed(bool value) { m_rigidXformDeformed = value; }
	void SetXformOnDeformed(bool value) { m_xformOnDeformed = value; }
	void SetDatumName(const QString value) { m_datumName = value; }
	void SetAverageAcrossRegions(bool value) { m_useRegions = !value; }
	void SetUseRegions(bool value) { m_useRegions = value; }
	void SetIncludeFeatureBounds(bool value) { m_includeFeatureBounds = value; }
	void SetUserRegionDefinition(const cowListString& value) { m_userRegionDefintion = value; }
	void ResetUserRegionDefinition() { m_userRegionDefintion.Clear(); }


private:
	odpCQuantityToPlotEnm m_quantityToPlot; // 0, 0
	bool m_average; // 4
	bool m_averageDisplayedOnly; // 5
	float m_averageCriteria; // 8, 2
	odmComputationMethodEnm m_computationMethod; // 12, 3
	shpExtrapolationMethodEnm m_extrapolationMethod;
	bool m_useRegions; // 16
	bool m_includeFeatureBounds; // 17
	odmAveragingRegionsEnm m_regionBoundaries; // 20, 5
	cowListString m_userRegionDefintion; // 24
	resComplexDisplayEnm m_numericForm; // 56, 14
	float m_complexAngle; // 60, 15
	resSectionResultsEnm m_sectionResults; // 64, 16
	odmEnvelopeOperatorEnm m_envelopeOperator; // 68, 17
	odmEnvelopeDataLocationEnm m_envelopeDataLocation; // 72, 18
	odiCTransformTypeEnm m_xformType; // 76, 19
	odmPlyResultLocationEnm m_plyResultLocation; // 80, 20
	odmSectionPointSchemeEnm m_sectionPointScheme; // 84, 21
	bool m_rigidXformPrimary; // 88
	bool m_rigidXformDeformed; // 89
	bool m_xformOnDeformed; // 90
	QString	m_datumName; // 96, 12; 104, 13
};

#endif /* odpCResultOptionsCTX_h */