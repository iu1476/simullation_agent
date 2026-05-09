#ifndef odbFieldValue_h
#define odbFieldValue_h

// Begin local includes
#include <cowCOW.h>
#include <odbEnum.h>
#include <odbFieldValueData.h>
#include <odbInstance.h>
#include <odbSectionPoint.h>
// TODO
//#include <atrtranslate.h>
#include <nexExceptionHandling.h>
#include <odbExceptions.h>
// End local includes

//
// Forward declarations
//
class odbSubField;
class odbField;
class odaFieldValueIntObj;

static bool m_invar_warn_printed;


class odbFieldValue
{
	friend class odbFieldValueList;
	friend class odbMathUtil;

public:
	// documented and supported user interfaces

	odbEnum::odbResultPositionEnum position() const { return _position; };
	odbEnum::odbDataTypeEnum type() const { return _dataType; };
	odbEnum::odbPrecisionEnum precision() const { return _precision; }
	const odbInstance& instance() const { return _instance.ConstGet(); };

	int elementLabel() const { return _elementLabel; };
	int nodeLabel() const { return _nodeLabel; };
	int integrationPoint() const { return _integrationPoint; };
	QString baseElementType() const { return _elementType; };
	odbEnum::odbElementFaceEnum face() const { return _face; };
	const odbSectionPoint& sectionPoint() const { return _sectionPoint; };
	odbSequenceSequenceFloat localCoordSystem() const;
	odbSequenceSequenceDouble localCoordSystemDouble() const;

	// data
	const float* data(int& numVal) const 
	{
		if (_precision == odbEnum::DOUBLE_PRECISION)
		{
			odbException exc(odb_TEXT_MESSAGE, ("Data is double precision. Use dataDouble()"));
			SAM_THROW(exc);
		}
		numVal = _data.width();
		return _data.ConstGet();
	};

	const float* conjugateData(int& numVal) const 
	{
		if (_precision == odbEnum::DOUBLE_PRECISION)
		{
			odbException exc(odb_TEXT_MESSAGE, ("Data is double precision. Use conjugateDataDouble()"));
			SAM_THROW(exc);
		}
		numVal = _data.width();
		return _data.ConstGet2();
	};

	const double* dataDouble(int& numVal) const {
		if (_precision == odbEnum::SINGLE_PRECISION)
		{
			odbException exc(odb_TEXT_MESSAGE, ("Data is single precision. Use data()"));
			SAM_THROW(exc);
		}
		numVal = _data.width();
		return _data.ConstGetDouble();
	};

	const double* conjugateDataDouble(int& numVal) const {
		if (_precision == odbEnum::SINGLE_PRECISION)
		{
			odbException exc(odb_TEXT_MESSAGE, ("Data is single precision. Use conjugateData()"));
			SAM_THROW(exc);
		}
		numVal = _data.width();
		return _data.ConstGetDouble2();
	};

	odbSequenceFloat data() const {
		if (_precision == odbEnum::DOUBLE_PRECISION)
		{
			odbException exc(odb_TEXT_MESSAGE, ("Data is double precision. Use dataDouble()"));
			SAM_THROW(exc);
		}
		return odbSequenceFloat(_data.ConstGet(), _data.width());
	};

	odbSequenceFloat conjugateData() const {
		if (_precision == odbEnum::DOUBLE_PRECISION)
		{
			odbException exc(odb_TEXT_MESSAGE, ("Data is double precision. Use conjugateDataDouble()"));
			SAM_THROW(exc);
		}
		return odbSequenceFloat(_data.ConstGet2(), _data.width());
	};

	odbSequenceDouble dataDouble() const {
		if (_precision == odbEnum::SINGLE_PRECISION)
		{
			odbException exc(odb_TEXT_MESSAGE, ("Data is single precision. Use data()"));
			SAM_THROW(exc);
		}
		return odbSequenceDouble(_data.ConstGetDouble(), _data.width());
	};

	odbSequenceDouble conjugateDataDouble() const {
		if (_precision == odbEnum::SINGLE_PRECISION)
		{
			odbException exc(odb_TEXT_MESSAGE, ("Data is single precision. Use conjugateData()"));
			SAM_THROW(exc);
		}
		return odbSequenceDouble(_data.ConstGetDouble2(), _data.width());
	};

	// invariants
	float magnitude() const;
	float mises() const;
	float tresca() const;
	float press() const;
	float inv3() const;

	float maxPrincipal() const;
	float midPrincipal() const;
	float minPrincipal() const;

	float maxInPlanePrincipal() const;
	float minInPlanePrincipal() const;
	float outOfPlanePrincipal() const;

	// undocumented and unsupported

	odbFieldValue();
	odbFieldValue(odbEnum::odbResultPositionEnum position,
		odbEnum::odbDataTypeEnum dataType,
		const odbInstanceCOW& instance,
		bool _engineeringTensor,
		const QString& _elementType,
		const odbSectionPoint& _SectionPoint,
		odbEnum::odbPrecisionEnum precision);
	odbFieldValue(odbEnum::odbResultPositionEnum position,
		odbEnum::odbDataTypeEnum dataType,
		const odbInstanceCOW& instance,
		odbEnum::odbPrecisionEnum precision);

	bool isTensor() const {
		return _dataType == odbEnum::TENSOR_3D_FULL ||
			_dataType == odbEnum::TENSOR_3D_PLANAR ||
			_dataType == odbEnum::TENSOR_3D_SURFACE ||
			_dataType == odbEnum::TENSOR_2D_PLANAR ||
			_dataType == odbEnum::TENSOR_2D_SURFACE;
	};
	bool hasLocalCoordSys() const { return _localCoordSystem.width() > 0; };
	const odbFieldValueData& ConstGetData() const { return _data; };
	void SetEngineeringTensorFlag(bool flag) { _engineeringTensor = flag; };
	bool engineeringTensorFlag() const { return _engineeringTensor; };
	void SetElementType(const QString& elType) { _elementType = elType; };
	void BorrowData(const float* data, int width) { _data.BorrowData(data, width); };
	void BorrowData(const double* data, int width) { _data.BorrowData(data, width); };
	// Use this interface carefully, only for the object with same width
	void BorrowData(const float* data) { _data.BorrowData(data); };
	void BorrowData(const double* data) { _data.BorrowData(data); };
	void BorrowConjugateData(const float* data) { _data.BorrowConjugateData(data); };
	void BorrowConjugateData(const double* data) { _data.BorrowConjugateData(data); };
	void SetConjugateData(const float* data) { _data.SetConjugateData(data); };
	void SetConjugateData(const double* data) { _data.SetConjugateData(data); };
	void BorrowLCS(const float* data, int width) { _localCoordSystem = odbFieldValueData(width, odbEnum::SINGLE_PRECISION); _localCoordSystem.SetData(data); };
	void BorrowLCS(const double* data, int width) { _localCoordSystem = odbFieldValueData(width, odbEnum::DOUBLE_PRECISION); _localCoordSystem.SetData(data); };
	void SetData(float data);
	void SetData(double data);
	void SetData(const float* data, int width);
	void SetData(const double* data, int width);
	void SetData(const odbSequenceFloat& ssd) { _data = odbFieldValueData(ssd); };
	void SetData(const odbSequenceDouble& ssd) { _data = odbFieldValueData(ssd); };
	void SetData(const odbFieldValueData& data) { _data = data; };
	float invariant(odbEnum::odbInvariantEnum inv) const;

private:
	// members
	odbEnum::odbResultPositionEnum _position; //4 1
	odbEnum::odbDataTypeEnum _dataType; //8 2
	odbEnum::odbPrecisionEnum _precision;//12 3
	odbInstanceCOW _instance; //16 
	int _elementLabel; //32 8
	int _nodeLabel; //36 9
	int _integrationPoint;//40 10
	odbEnum::odbElementFaceEnum _face; //44 11
	odbSectionPoint _sectionPoint; //48
	odbFieldValueData _localCoordSystem; //72
	odbFieldValueData _data; //112
	bool _engineeringTensor; //152
	QString _elementType;//160
};

COWCOW_DECL(odbFieldValue)

#endif // odbFieldValue_h