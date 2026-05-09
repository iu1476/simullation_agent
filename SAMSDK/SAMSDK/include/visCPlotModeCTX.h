/* -*- mode: c++ -*- */
#ifndef visCPlotModeCTX_h
#define visCPlotModeCTX_h

//
// Begin local includes
//
#include <visCContourCTX.h>
#include <visCSymbolCTX.h>
#include <odpCOrientCTX.h>
#include <odpCDisplayBodyCTX.h>
#include <odpCStreamCTX.h>
#include <odpCCutCTX.h>
#include <odpCFreeBodyCTX.h>
#include <odpCCommonCTX.h>

//
// SECTION: Class definition for visCPlotModeCTX
//

class visCPlotModeCTX
{
public:
	visCPlotModeCTX();
	visCPlotModeCTX(const visCPlotModeCTX&);
	~visCPlotModeCTX();

	// Operators
	bool operator==(const visCPlotModeCTX&) const;
	bool operator!=(const visCPlotModeCTX&) const;
	visCPlotModeCTX& operator=(const visCPlotModeCTX&);

	// Get methods
	const visCContourCTX& ConstContourPlotCTX() const { return contourPlotCTX; }
	visCContourCTX& ContourPlotCTX() { return contourPlotCTX; }
	uint ContourCount() const { return contourPlotCTX.ModifyCount(); }

	const visCSymbolCTX& ConstSymbolPlotCTX() const { return symbolPlotCTX; }
	visCSymbolCTX& SymbolPlotCTX() { return symbolPlotCTX; }
	uint SymbolCount() const { return symbolPlotCTX.ModifyCount(); }

	const odpCOrientCTX& ConstOrientPlotCTX() const { return orientPlotCTX; }
	odpCOrientCTX& OrientPlotCTX() { return orientPlotCTX; }
	uint OrientCount() const { return orientPlotCTX.ModifyCount(); }

	const odpCDisplayBodyCTX& DisplayBodyCTX() const { return displayBodyCTX; }
	odpCDisplayBodyCTX& DisplayBodyCTX() { return displayBodyCTX; }
	uint DisplayBodyCount() const { return displayBodyCTX.ModifyCount(); }

	const odpCCommonCTX& ConstViewPlotCTX() const { return viewPlotCTX; }
	const odpCCommonCTX& ProbeCTX() const { return probeModeCTX; }
	odpCCommonCTX& ProbeCTX() { return probeModeCTX; }

	const odpCCutCTX& ConstCutCTX() const { return cutCTX; }
	odpCCutCTX& CutCTX() { return cutCTX; }

	const odpCFreeBodyCTX& ConstFreeBodyCTX() const { return freeBodyCTX; }
	odpCFreeBodyCTX& FreeBodyCTX() { return freeBodyCTX; }

	const odpCStreamCTX& ConstStreamCTX() const { return streamCTX; }
	odpCStreamCTX& StreamCTX() { return streamCTX; }

	const odpCCommonCTX& CommonCTX() const { return commonCTX; }
	const odpCCommonCTX& SuperimpCTX() const { return superimpCTX; }
	odpCCommonCTX& CommonCTX() { return commonCTX; }

	// Set methods
	void SetContourPlotCTX(const visCContourCTX&);
	void SetSymbolPlotCTX(const visCSymbolCTX&);
	void SetOrientPlotCTX(const odpCOrientCTX&);
	void SetDisplayBodyCTX(const odpCDisplayBodyCTX&);

	void SetCutCTX(const odpCCutCTX&);
	void SetFreeBodyCTX(const odpCFreeBodyCTX&);
	void SetStreamCTX(const odpCStreamCTX&);

	void SetCommonCTX(const odpCCommonCTX&);
	void SetSuperimpCTX(const odpCCommonCTX&);

private:

	void UpdateViewCTX();

	visCContourCTX contourPlotCTX; // 0
	visCSymbolCTX symbolPlotCTX; // 328
	odpCOrientCTX orientPlotCTX; // 880
	odpCDisplayBodyCTX displayBodyCTX; // 992
	odpCCutCTX cutCTX; // 1112
	odpCFreeBodyCTX freeBodyCTX; // 2480
	odpCStreamCTX streamCTX;  // 2744
	odpCCommonCTX probeModeCTX; // 2784
	odpCCommonCTX viewPlotCTX; // 3200
	odpCCommonCTX commonCTX; // 3616
	odpCCommonCTX superimpCTX; // 4032
};

inline void
visCPlotModeCTX::SetContourPlotCTX(
	const visCContourCTX& value
)
{
	contourPlotCTX = value;
	contourPlotCTX.UpdateModifyCount();
}

inline void
visCPlotModeCTX::SetSymbolPlotCTX(
	const visCSymbolCTX& value
)
{
	symbolPlotCTX = value;
	symbolPlotCTX.UpdateModifyCount();
}

inline void
visCPlotModeCTX::SetOrientPlotCTX(
	const odpCOrientCTX& value
)
{
	orientPlotCTX = value;
	orientPlotCTX.UpdateModifyCount();
}

inline void
visCPlotModeCTX::SetDisplayBodyCTX(
	const odpCDisplayBodyCTX& value
)
{
	displayBodyCTX = value;
	displayBodyCTX.UpdateModifyCount();
}

inline void
visCPlotModeCTX::SetCutCTX(
	const odpCCutCTX& value
)
{
	cutCTX = value;
	cutCTX.UpdateModifyCount();
}

inline void
visCPlotModeCTX::SetFreeBodyCTX(
	const odpCFreeBodyCTX& value
)
{
	freeBodyCTX = value;
	freeBodyCTX.UpdateModifyCount();
}

inline void
visCPlotModeCTX::SetSuperimpCTX(const odpCCommonCTX& value)
{
	superimpCTX = value;
	superimpCTX.UpdateModifyCount();
}


#endif /* visCPlotModeCTX_h */