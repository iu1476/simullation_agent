/* -*- mode: c++ -*- */
#ifndef anmCAnimationOptionsCTX_h
#define anmCAnimationOptionsCTX_h

//
// SECTION: System includes
//
#include <QString>
//
// Begin Local Includes
//
#include <BasicConstants.h>
#include <anmCEnums.h>
#include <g3dTypes.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

class anmCAnimationOptionsCTX
{
public:
	anmCAnimationOptionsCTX();
	anmCAnimationOptionsCTX(const anmCAnimationOptionsCTX& context);
	~anmCAnimationOptionsCTX();

	const anmCAnimationOptionsCTX& operator=(const anmCAnimationOptionsCTX& context);
	bool operator==(const anmCAnimationOptionsCTX&) const;
	bool operator!=(const anmCAnimationOptionsCTX&) const;

	//Global settings methods
	void SetFrameRate(const int value) { m_frameRate = value; }
	void SetMode(const anmCAnimMode value) { m_mode = value; }
	bool SetCounter(const bool value);

	int FrameRate() const { return m_frameRate; }
	anmCAnimMode Mode() const { return m_mode; }
	bool Counter() const { return m_counter; }

	// These two methods are used to track whether the object has been used
	// to create a plot.
	void SetAccessed() { m_accessed = true; }
	bool Accessed() { return m_accessed; }

	//Scalefactor methods
	anmCAnimRelativeScaling Scaling() const { return m_scaling; }
	int NumSFFrames() const { return m_numSFFrames; }

	void SetScaling(anmCAnimRelativeScaling value) { m_scaling = value; }
	void SetNumSFFrames(int value) { m_numSFFrames = value; }

	//TimeHistory methods
	anmCTimeHistoryModeEnm THMode() const { return m_thMode; }
	float StartTime() const { return m_startTime; }
	float EndTime() const { return m_endTime; }
	float TimeStep() const { return m_timeStep; }
	bool AutoStartTime() const { return m_autoStartTime; }
	bool AutoEndTime() const { return m_autoEndTime; }

	void SetTHMode(anmCTimeHistoryModeEnm thMode) { m_thMode = thMode; }
	void SetStartTime(float startTime) { m_startTime = startTime; }
	void SetEndTime(float endTime) { m_endTime = endTime; }
	void SetTimeStep(float timeStep) { m_timeStep = timeStep; }
	void SetAutoStartTime(bool tf) { m_autoStartTime = tf; }
	void SetAutoEndTime(bool tf) { m_autoEndTime = tf; }

	//XY
	bool XYLine() const { return m_xyLine; }
	bool XYSymbol() const { return m_xySymbol; }
	bool XYUseHighlight() const { return m_xyUseHighlight; };

	g3dLineStyleEnum XYLineStyle() const { return m_xyLineStyle; }
	g3dLineThicknessEnum XYLineThickness() const { return m_xyLineThickness; }
	const QString& XYLineColor() const { return m_xyLineColor; }

	g3dMarkerEnum XYSymbolMarker() const { return m_xySymbolMarker; }
	g3dMarkerSizeEnum XYSymbolSize() const { return m_xySymbolSize; }
	const QString& XYSymbolColor() const { return m_xySymbolColor; }

	void SetXYLine(bool showLine) { m_xyLine = showLine; }
	void SetXYSymbol(bool useSymbol) { m_xySymbol = useSymbol; }
	void SetXYUseHighlight(bool useHighlight) { m_xyUseHighlight = useHighlight; }

	void SetXYLineStyle(g3dLineStyleEnum style)
	{
		m_xyLineStyle = style;
	}
	void SetXYLineThickness(g3dLineThicknessEnum thick)
	{
		m_xyLineThickness = thick;
	}
	void SetXYLineColor(QString col) { m_xyLineColor = col; }

	void SetXYSymbolMarker(g3dMarkerEnum marker)
	{
		m_xySymbolMarker = marker;
	}
	void SetXYSymbolSize(g3dMarkerSizeEnum size)
	{
		m_xySymbolSize = size;
	}
	void SetXYSymbolColor(QString col) { m_xySymbolColor = col; }

	// Method to obtain current count of the animation options
	// modify count. Will be used to determine whether display
	// lists need to be regenerated.
	unsigned int ModifyCount() const { return m_modifyCount; }

	// method for updating m_modifyCount
	void UpdateModifyCount() { m_modifyCount++; }

protected:

private:

	// - m_mode is the animation mode. Value is Once, Swing, or Loop
	// - m_frameRate is the animation speed.
	// - m_counter indicates whether the animation status should be displayed
	// or not

	int m_frameRate; // 0, 0
	anmCAnimMode m_mode; // 4, 1
	bool m_counter; // 8

	bool m_accessed; // 9

	// for scale factor animation
	anmCAnimRelativeScaling m_scaling; // 12, 3
	int m_numSFFrames; // 16, 4

	// for time history animation
	// - if timeBased is true, the animation is based on model time increment 
	// if timeBased is false it is frame based
	// - timeStep is the model time increment between animation frames
	// - startTime is the first model time of the animation
	// - endTime is the end model time of the animation
	anmCTimeHistoryModeEnm m_thMode; // 20, 5
	float m_timeStep; // 24, 6
	float m_startTime; // 28, 7
	float m_endTime; // 32, 8

	bool m_autoStartTime; // 36
	bool m_autoEndTime; // 37
	//XY
	bool m_xyLine; // 38
	bool m_xySymbol; // 39
	bool m_xyUseHighlight; // 40

	g3dLineStyleEnum m_xyLineStyle; // 44, 11
	g3dLineThicknessEnum m_xyLineThickness; // 48, 12
	QString m_xyLineColor; // 56, 7; 64, 8

	g3dMarkerEnum m_xySymbolMarker; // 72, 18
	g3dMarkerSizeEnum m_xySymbolSize; // 76, 19
	QString m_xySymbolColor; // 80, 10; 88, 11

	//
	// count required for display lists
	unsigned int m_modifyCount; // 96, 24

};

#endif /* anmCAnimationOptionsCTX_h */