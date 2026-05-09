/* -*- mode: c++ -*- */
#ifndef gnwContourNode_h
#define gnwContourNode_h

//
// SECTION: System includes
//

//
// Begin local includes
//
#include <gnwAssembler.h>

#include <gnwSocket.h>

#include <g3dColor.h>
#include <cowListFloat.h>
#include <BasicConstants.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//

class gnwContourNode : public gnwAssembler
{
public:
	gnwContourNode();
	~gnwContourNode();

	//////////////////////////////
	// DNOTE: ContourNode uses Scalar Pin 0 to determine the contours.
	// the scalar is mapped to an index and placed on ordinal
	// pin 0. Any existing data on ordinal pin 0 is lost.
	// 
	// DNOTE: The scalar data can be continued if desired, the default is
	// to drop the scalar value from the stream (i.e. consumed).
	//
	// DNOTE: All other data is transmitted according to the interpolation
	// rules of gnwAssembler.
	//
	// DNOTE: This class will turn 3D primitives into their 2D faces and 
	// then contour them.

	void Connect(gnwNode*);

	//////////////////////////
	// Settings
	void SetLowScalar(float s) { low = _low = s; }
	void SetHighScalar(float s) { high = _high = s; }
	void SetIntervalValues(const cowListFloat& val);
	void RelaxLowLimit() { _low = -FLT_MAX; }
	void RelaxHighLimit() { _high = FLT_MAX; }
	void SetEdgeColor(const g3dColor& color) { edgeColor = color; }

	void SetNumLevels(int n) { numLevels = n; }
	void SetUseLog(bool val) { useLog = val; }

	// For compatibility with that lousy program /Post. See notes in .C
	// DNOTE: SetNumLevels must be set prior to calling these functions.
	void SetLowColorFromSpectrum(bool b = true);
	void SetHighColorFromSpectrum(bool b = true);

	//////////////////////////
	// Generate mapping
	void GenerateMapping();

	//////////////////////////
	// Modes
	void ShowFace(bool b = true) { showFace = b; }
	void DropScalar(bool b = true) { dropScalar = b; }
	void ShowEdge(bool b = false) { showEdge = b; }

	void Enable(const gnwPinSet& ps);
	gnwSocket Compact();
	void Flush();
	void Sync();

protected:

	void Process(gnwGRPrimitiveEnum);

private:

	gnwNode* next; // 8176, 1022

	float low; // 8184, 2046
	float _low; // 8188, 2047
	float high; // 8192, 2048
	float _high; // 8196, 2049
	cowListFloat intervalValues; // 8200
	float iLength; // 8232, 2058 interval length;
	// DNOTE: numLevels indicates the number of levels between the
	// high and low values, not including these levels.
	int numLevels; // 8236, 2059
	bool useLog; // 8240

	// The following two bools allows the user to modify
	// the color map to indicate that the extreme colors
	// should be obtained from the spectrum.
	// This is useful when the user sets the max/min contour
	// range and wants to keep the same spectrum, but have
	// all values outside the range in the specified color, as
	// opposed to using the default spectrum and coloring
	// outside the range using the high/low colors.
	bool lowColorFromSpectrum; // 8241
	bool highColorFromSpectrum; // 8242

	bool showFace; // 8243
	bool dropScalar; // 8244
	bool showEdge; // 8245

	g3dColor edgeColor; // 8248, 2062; 8252, 2063; 8256, 2064, 8260, 2065

	gnwPinSet psIn; // 8264
	gnwPinSet psOut; // 8484
	gnwSocket socket; // 8704, 1088

	///////////////////
	// DNOTE: WARNING: This is quite a large buffer
	int polyIndex[3]; // 8792, 2198; 8796, 2199; 8800, 2200
	int numV[3]; // 8804, 2201; 8808, 2202; 8812, 2203
	gnwVBuffer* poly[3][4 * gnwMaxNumContours]; // 8816, 1102
	gnwVBuffer vbuf[4 * gnwMaxNumContours]; // 11120
	int cur; // 22256, 5564
	int edgeIndex[2]; // 22260, 5565; 22264, 5566

	///////////////////
	// Utils: MapIdx and Poly
	void MapIdx(int idx, bool nonUniform = false);
	void SwapPoly(int a, int b);
	gnwVBuffer*& Poly(int polyIdx, int vertIdx);
	int& NumV(int polyIdx) { return numV[polyIndex[polyIdx]]; }

	///////////////////
	// Processing utils
	void SendVertex(int lineIdx, int idx);

	void ContourLine();
	void SendLine(int lineIdx, int idx);

	void ContourTri();
	void SendPoly(int polyIdx, int idx);

	void SplitPoly(int idx);
	void SendData(int polyIdx, int idx, bool sendData);
	void Interpolate(const gnwVBuffer&, const gnwVBuffer&, int level);
};


inline void gnwContourNode::SwapPoly(
	int a,
	int b
)
{
	// inline swapping
	polyIndex[a] ^= polyIndex[b];
	polyIndex[b] ^= polyIndex[a];
	polyIndex[a] ^= polyIndex[b];
}

inline gnwVBuffer*& gnwContourNode::Poly(
	int polyIdx,
	int vertIdx
)
{
	return poly[polyIndex[polyIdx]][vertIdx];
}

#endif // #ifdef gnwContourNode_h