/*-*- mode: c++ -*-*/
#ifndef visCSymbolCTX_h
#define visCSymbolCTX_h

//
// Begin local includes
//
#include <odpCSymbolCTX.h>
#include <visCEnums.h>

//
// SECTION: Class definition for visCSymbolCTX
//

class visCSymbolCTX : public odpCSymbolCTX
{
public:
	visCSymbolCTX();
	visCSymbolCTX(const visCSymbolCTX&);
	~visCSymbolCTX();

	// Operators
	bool operator==(const visCSymbolCTX&) const;
	bool operator!=(const visCSymbolCTX&) const;
	visCSymbolCTX& operator=(const visCSymbolCTX&);

	odpCVectorDisplayQuantityEnm VectorDisplayQuantity() const { return vectorDisplayQuantity; }
	const QString& VectorColorSpectrum() const { return vectorColorSpectrum; }
	int VectorIntervalNumber() const { return vectorIntervalNumber; }
	bool VectorMaxValueAutoComputeUse() const { return vectorMaxValueAutoComputeUse; }
	float VectorSpecifiedMaxValue() const { return vectorSpecifiedMaxValue; }
	bool VectorMinValueAutoComputeUse() const { return vectorMinValueAutoComputeUse; }
	float VectorSpecifiedMinValue() const { return vectorSpecifiedMinValue; }
	const QString& VectorBelowColor() const { return vectorBelowColor; }
	const QString& VectorAboveColor() const { return vectorAboveColor; }
	float RandomSamplingFactor() const { return randomSamplingFactor; }

	visCTensorDisplayQuantityEnm TensorDisplayQuantity() const { return tensorDisplayQuantity; }
	visCTensorDisplayPositionEnm TensorDisplayPosition() const { return tensorDisplayPosition; }
	const QString& TensorColorSpectrum() const { return tensorColorSpectrum; }
	int TensorIntervalNumber() const { return tensorIntervalNumber; }
	bool TensorMaxValueAutoComputeUse() const { return tensorMaxValueAutoComputeUse; }
	bool TensorMinValueAutoComputeUse() const { return tensorMinValueAutoComputeUse; }
	float TensorSpecifiedMaxValue() const { return tensorSpecifiedMaxValue; }
	float TensorSpecifiedMinValue() const { return tensorSpecifiedMinValue; }
	const QString& TensorBelowColor() const { return tensorBelowColor; }
	const QString& TensorAboveColor() const { return tensorAboveColor; }

	// Set methods
	void SetVectorDisplayQuantity(odpCVectorDisplayQuantityEnm value) { vectorDisplayQuantity = value; }
	void SetVectorColorSpectrum(const QString& value) { vectorColorSpectrum = value; }
	void SetVectorIntervalNumber(int value) { vectorIntervalNumber = value; }
	void SetVectorMaxValueAutoComputeUse(bool value) { vectorMaxValueAutoComputeUse = value; }
	void SetVectorSpecifiedMaxValue(float value) { vectorSpecifiedMaxValue = value; }
	void SetVectorMinValueAutoComputeUse(bool value) { vectorMinValueAutoComputeUse = value; }
	void SetVectorSpecifiedMinValue(float value) { vectorSpecifiedMinValue = value; }
	void SetVectorBelowColor(const QString& value) { vectorBelowColor = value; }
	void SetVectorAboveColor(const QString& value) { vectorAboveColor = value; }
	void SetRandomSamplingFactor(float value) { randomSamplingFactor = value; }

	// Set tensor options
	void SetTensorDisplayQuantity(visCTensorDisplayQuantityEnm value) { tensorDisplayQuantity = value; }
	void SetTensorDisplayPosition(visCTensorDisplayPositionEnm value) { tensorDisplayPosition = value; }
	void SetTensorColorSpectrum(const QString& value) { tensorColorSpectrum = value; }
	void SetTensorIntervalNumber(int value) { tensorIntervalNumber = value; }
	void SetTensorMaxValueAutoComputeUse(bool value) { tensorMaxValueAutoComputeUse = value; }
	void SetTensorMinValueAutoComputeUse(bool value) { tensorMinValueAutoComputeUse = value; }
	void SetTensorSpecifiedMaxValue(float value) { tensorSpecifiedMaxValue = value; }
	void SetTensorSpecifiedMinValue(float value) { tensorSpecifiedMinValue = value; }
	void SetTensorBelowColor(const QString& color) { tensorBelowColor = color; }
	void SetTensorAboveColor(const QString& color) { tensorAboveColor = color; }

	bool EqualAttributes(const visCSymbolCTX&) const;

protected:
	odpCVectorDisplayQuantityEnm vectorDisplayQuantity;
	QString vectorColorSpectrum;
	int vectorIntervalNumber;
	bool vectorMaxValueAutoComputeUse;
	float vectorSpecifiedMaxValue;
	bool vectorMinValueAutoComputeUse;
	float vectorSpecifiedMinValue;
	QString vectorBelowColor;
	QString vectorAboveColor;
	float randomSamplingFactor;

	// Tensor specific options
	visCTensorDisplayQuantityEnm tensorDisplayQuantity;
	visCTensorDisplayPositionEnm tensorDisplayPosition;
	QString tensorColorSpectrum;
	int tensorIntervalNumber;
	bool tensorMaxValueAutoComputeUse;
	float tensorSpecifiedMaxValue;
	bool tensorMinValueAutoComputeUse;
	float tensorSpecifiedMinValue;
	QString tensorBelowColor;
	QString tensorAboveColor;

private:
};

#endif /* visCSymbolCTX_h */