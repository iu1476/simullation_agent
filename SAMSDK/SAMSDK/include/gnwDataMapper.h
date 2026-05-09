#ifndef gnwDataMapper_h
#define gnwDataMapper_h

//
// SECTION: System includes
//

//
// Begin local includes
//

#include <gnwNode.h>
#include <gnwPinSet.h>
#include <gnwSocket.h>

#include <g3dColor.h>

#include <BasicConstants.h>
#include <cowListString.h>

//
// SECTION: Forward declarations
//

//
// SECTION: Constants
//

//
// SECTION: Class definition for gnwDataMapper
//


class gnwDataMapper : public gnwNode
{
public:

	gnwDataMapper();
	~gnwDataMapper();

	/////////////////////////////////////////////////
	// This class maps scalar data on scalar pin 0 to a color
	// ramp. The color is output on color pin 0. Any existing data
	// on color pin 0 is clobbered (ignored).
	//
	// This class will also map ordinal pin 0 using the color ramp.
	// If both scalar pin 0 and ordinal pin 0 are present in the
	// stream, the last specified datum will determine the mapped color
	//
	// This class does not assemble primitives.
	//
	// The scalar data can be continued if desired, the default is to
	// drop the scalar value from the stream (i.e. it is consumed).
	// The same holds true for the ordinal pin.
	//
	// All other data is transmitted without change.


	void Connect(gnwNode*);

	//////////////////////////
	// Settings
	void SetLowScalar(float s) { low = _low = s; }
	void SetHighScalar(float s) { high = _high = s; }
	void SetLowColor(const g3dColor& c) { lowColor = c; }
	void SetHighColor(const g3dColor& c) { highColor = c; }
	void SetUndefinedColor(const g3dColor& c) { undefinedColor = c; }
	void SetNumLevels(int n) { numLevels = n; numGenLevels = numLevels; }
	g3dColor GetColor(int level) { return colorMap[level]; }


	void RelaxHighLimit() { _high = FLT_MAX; }
	void RelaxLowLimit() { _low = -FLT_MAX; }

	//////////////////////////
	// Modes
	void DropScalar(bool b = true) { dropScalar = b; }
	void DropOrdinal(bool b = true) { dropOrdinal = b; }

	// For compatibility with that lousy program /Post. See notes in .C
	// DNOTE: SetNumLevels must be set prior to calling these functions.
	void SetLowColorFromSpectrum(bool b = true);
	void SetHighColorFromSpectrum(bool b = true);

	//////////////////////////
	// Generate directive for the spectrum.
	//
	// DNOTE: WARNING: This is modal and depends upon the current settings.
	void GenerateSpectrum(gnwSpectrumEnum, float = 1.0f);
	void ModifySpectrum(const cowListString& colors, float alpha = 1.0f);

	//////////////////////////
	// The stream protocol

	void Enable(const gnwPinSet&);
	gnwSocket Compact();
	void Flush();
	void Sync();

	void Begin(gnwGRPrimitiveEnum);
	void Vertex(const g3dPoint&);
	void End();

	void Ordinal(gnwPin, int);
	void Cardinal(gnwPin, uint);
	void Bool(gnwPin, bool);
	void Color(gnwPin, const g3dColor&);
	void Normal(gnwPin, const g3dVector&);
	void Scalar(gnwPin, float);
	void Vector(gnwPin, const g3dVector&);
	void Tensor(gnwPin, const g3dTensor&);

	/////////////////////////////////////////////////
	// This class filters out all ordinal pins except those with the high/low index.
	// This is done to support the continuous contour option, by passing the
	// scalar data along to the data mapper. 
	//
	// This class requires that ordinal pin 0 and scalar pin 0 be enabled.
	//
	// All data is transmitted without change, except for ordinal data on pin 0
	// that are between the high and low. This data is consumed.

	class Filter : public gnwNode
	{
	public:

		Filter();
		~Filter();

		void Connect(gnwNode*);

		//////////////////////////
		// Settings
		void SetNumLevelIn(const int n) { numLevelIn = n; }
		void SetNumLevelOut(const int n) { numLevelOut = n; }

		// DNOTE: SetNumLevelOut must be set prior to calling these functions.
		void SetLowColorFromSpectrum(bool b = true);
		void SetHighColorFromSpectrum(bool b = true);

		//////////////////////////
		// The stream protocol

		void Enable(const gnwPinSet&);
		gnwSocket Compact();
		void Flush();
		void Sync();

		void Begin(gnwGRPrimitiveEnum);
		void Vertex(const g3dPoint&);
		void End();

		void Ordinal(gnwPin, int);
		void Cardinal(gnwPin, uint);
		void Bool(gnwPin, bool);
		void Color(gnwPin, const g3dColor&);
		void Normal(gnwPin, const g3dVector&);
		void Scalar(gnwPin, float);
		void Vector(gnwPin, const g3dVector&);
		void Tensor(gnwPin, const g3dTensor&);

	protected:

	private:
		gnwNode* next; // 8, 1

		int numLevelIn; // 16, 4
		int numLevelOut; // 20, 5
		bool lowColorFromSpectrum; // 24
		bool highColorFromSpectrum; // 25
		int ordinalPin; // 28, 7
		int ordinalValue; // 32, 8
		int scalarPin; // 36, 9
		float scalarValue; // 40, 10

		gnwSocket socket; // 48
	};

protected:

private:

	gnwNode* next; // 8, 1

	float low; // 16, 4
	float _low; // 20, 5
	float high; // 24, 6
	float _high; // 28, 7

	// DNOTE: numLevels indicates the number of levels between the
	// high and low values, not including these levels.
	int numLevels; // 32, 8
	// DNOTE: numGenLevels indicates the number of levels used
	// to generate the spectrum. If either of the high or
	// low colors are from the spectrum, numLevels will be
	// decremented but numGenLevels remains unchanged.
	int numGenLevels; // 36, 9

	// The following two bools allows the user to modify
	// the color map to indicate that the extreme colors
	// should be obtained from the spectrum.
	// This is useful when the user sets the max/min contour
	// range and wants to keep the same spectrum, but have
	// all values outside the range in the specified color, as
	// opposed to using the default spectrum and coloring
	// outside the range using the high/low colors.
	bool lowColorFromSpectrum; // 40
	bool highColorFromSpectrum; // 41

	g3dColor lowColor; // 44, 11; 48, 12; 52, 13; 56, 14
	g3dColor highColor; // 60, 15; 64, 16; 68, 17; 72, 18
	g3dColor undefinedColor; // 76, 19; 80, 20; 84, 21; 88, 22
	g3dColor colorBuffer[gnwMaxNumDataIndex + 2]; // +2 for low and high

	g3dColor* const colorMap;  // 4224, 528

	bool dropScalar; // 4232
	bool dropOrdinal; // 4233

	gnwPinSet psIn; // 4236
	gnwPinSet psOut; // 4456
	gnwSocket socket; // 4680, 585
};

#endif // #ifdef gnwDataMapper_h