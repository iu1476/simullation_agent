/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: visCContourCTX.h
//
// Description:
//
// Header file for defining the class for the contour plot options context.
//

#ifndef visCContourCTX_h
#define visCContourCTX_h

//
// Begin local includes
//
#include <odpCContourCTX.h>
#include <visCEnums.h>
#include <cowListFloat.h>
#include <cowListString.h>
#include <odiCTypes.h>

//
// SECTION: Class definition for visCContourCTX
//

class visCContourCTX : public odpCContourCTX
{
public:
	// Constructors/destructor
	visCContourCTX();
	visCContourCTX(const visCContourCTX&);
	visCContourCTX(const odpCContourCTX&, const visCContourCTX&);
	~visCContourCTX();

	// Operators
	bool operator==(const visCContourCTX&) const;
	bool operator!=(const visCContourCTX&) const;
	visCContourCTX& operator=(const visCContourCTX&);

	// Get methods
	visCContourStyleEnm ContourStyle() const
	{
		return contourStyle;
	}
	odpCIntervalTypeEnm IntervalType() const
	{
		return intervalType;
	}
	int UniformIntervalNumber() const
	{
		return uniformIntervalNumber;
	}
	bool MaxValueAutoComputeUse() const
	{
		return maxValueAutoComputeUse;
	}
	float SpecifiedMaxValue() const
	{
		return specifiedMaxValue;
	}
	bool MinValueAutoComputeUse() const
	{
		return minValueAutoComputeUse;
	}
	float SpecifiedMinValue() const
	{
		return specifiedMinValue;
	}
	const cowListFloat& IntervalValues() const
	{
		return intervalValues;
	}
	const QString& ColorSpectrum() const
	{
		return colorSpectrum;
	}
	visCContourOutsideLimitsModeEnm OutsideLimitsMode() const
	{
		return outsideLimitsMode;
	}
	const QString& OutsideLimitsBelowColor() const
	{
		return outsideLimitsBelowColor;
	}
	const QString& OutsideLimitsAboveColor() const
	{
		return outsideLimitsAboveColor;
	}
	visCContourAnimLimitsEnm ContourAnimLimitType() const
	{
		return contourAnimLimitType;
	}
	bool ExtrapAver() const
	{
		return extrapAver;
	}
	bool ShowMinLocation() const
	{
		return showMinLocation;
	}
	bool ShowMaxLocation() const
	{
		return showMaxLocation;
	}
	bool UserSetIntervals() const
	{
		return userSetIntervals;
	}

	// Set methods
	void SetContourStyle(visCContourStyleEnm value)
	{
		contourStyle = value;
	}
	void SetIntervalType(odpCIntervalTypeEnm value)
	{
		intervalType = value;
	}
	void SetUniformIntervalNumber(int value)
	{
		uniformIntervalNumber = value;
	}
	void SetMaxValueAutoComputeUse(bool value)
	{
		maxValueAutoComputeUse = value;
	}
	void SetSpecifiedMaxValue(float value)
	{
		specifiedMaxValue = value;
	}
	void SetMinValueAutoComputeUse(bool value)
	{
		minValueAutoComputeUse = value;
	}
	void SetSpecifiedMinValue(float value)
	{
		specifiedMinValue = value;
	}
	void SetColorSpectrum(const QString& value);
	void SetOutsideLimitsMode(const visCContourOutsideLimitsModeEnm value)
	{
		outsideLimitsMode = value;
	}
	void SetOutsideLimitsBelowColor(const QString& value)
	{
		outsideLimitsBelowColor = value;
	}
	void SetOutsideLimitsAboveColor(const QString& value)
	{
		outsideLimitsAboveColor = value;
	}
	void SetContourAnimLimitType(visCContourAnimLimitsEnm value)
	{
		contourAnimLimitType = value;
	}
	void SetShowMinLocation(bool value)
	{
		showMinLocation = value;
	}
	void SetShowMaxLocation(bool value)
	{
		showMaxLocation = value;
	}

	bool EqualAttributes(const visCContourCTX&) const;
	void SetUserIntervalValues(const cowListFloat& values);
	void InitializeIntervalValues(float autoMaxValue, float autoMinValue);

protected:
	visCContourStyleEnm contourStyle; // 192, 48
	odpCIntervalTypeEnm intervalType; // 196, 49
	int uniformIntervalNumber; // 200, 50
	bool maxValueAutoComputeUse; // 204
	float specifiedMaxValue; // 208, 52
	bool minValueAutoComputeUse; // 212
	float specifiedMinValue; // 216, 54
	cowListFloat intervalValues; // 224, 56
	bool userSetIntervals; // 256
	QString colorSpectrum; // 264, 33; 272, 34
	// The following indicates that we should use the /Post algorithm
	// for determining the contour limits. This means the following:
	// - if using both min and max auto compute, do nothing special,
	// except change legend to leave out the above/below blocks.
	// - if user specified max value, shift the spectrum down by
	// one so that the regions with the value greater than the
	// specified are colored using the max spectrum color. Again,
	// ignore the above/below colors.
	// - if the user specified min value, shift the spectrum down by
	// one so that the regions with the value less than the specified
	// are colored using the min spectrum color. Again, ignore the
	// above/below colors.
	visCContourOutsideLimitsModeEnm outsideLimitsMode; // 280,70
	QString outsideLimitsBelowColor; // 288, 36; 296, 37
	QString outsideLimitsAboveColor; // 304, 38; 312, 39
	visCContourAnimLimitsEnm contourAnimLimitType; // 320, 80
	bool extrapAver; // 324
	bool showMinLocation; // 325
	bool showMaxLocation; // 326

private:
};

#endif /* visCContourCTX_h */