/* -*- mode: c++ -*- */
#ifndef odiKMaxMinScalar_h
#define odiKMaxMinScalar_h

//
// Begin local includes
//
#include <BasicConstants.h>
#include <utfResEnum.h>

#include <odiKBaseInstanceShortcut.h>
#include <odiKElementClassShortcut.h>

//
// SECTION: Forward declarations
//
class odiKPartInstance;

//
// SECTION: Class definition
//

class odiKMaxMinScalar
{
public:
	odiKMaxMinScalar(const float value = FLT_MAX);
	~odiKMaxMinScalar();

	void Reset(const float value = FLT_MAX);

	float Value() const { return value; }
	resOutputPositionEnm OutputPosition() const { return outputPosition; }

	odiKBaseInstanceShortcut PartInstanceShortcut() const { return partInstanceSC; }
	const odiKPartInstance& ConstPartInstance() const;

	uint MeshNodeIndex() const { return meshNodeIndex; }
	int RegionIndex() const { return regionIndex; }
	odiKElementClassShortcut ElementClassShortcut() const { return elementClassSC; }
	const odiKElementClass& ConstElementClass() const;
	uint ElemIndex() const { return elemIndex; }
	int ElemFaceIndex() const { return elemFaceIndex; }
	int ElemNodeIndex() const { return elemNodeIndex; }
	int ElemIntPtIndex() const { return elemIntPtIndex; }
	int SectionPtIndex() const { return sectionPtIndex; }

	void SetValue(const float val) { value = val; }
	void SetOutputPosition(const resOutputPositionEnm val) { outputPosition = val; }
	void SetPartInstance(const odiKBaseInstanceShortcut& piSC) { partInstanceSC = piSC; }
	void SetMeshNodeIndex(const uint val) { meshNodeIndex = val; }
	void SetRegionIndex(const int val) { regionIndex = val; }
	void SetElementClass(const odiKElementClassShortcut& ecSC) { elementClassSC = ecSC; }
	void SetElemIndex(const uint val) { elemIndex = val; }
	void SetElemFaceIndex(const int val) { elemFaceIndex = val; }
	void SetElemNodeIndex(const int val) { elemNodeIndex = val; }
	void SetElemIntPtIndex(const int val) { elemIntPtIndex = val; }
	void SetSectionPtIndex(const int val) { sectionPtIndex = val; }

private:
	float value;

	resOutputPositionEnm outputPosition;

	odiKBaseInstanceShortcut partInstanceSC;

	uint meshNodeIndex;
	int regionIndex;
	odiKElementClassShortcut elementClassSC;
	uint elemIndex;
	int elemFaceIndex;
	int elemNodeIndex;
	int elemIntPtIndex;
	int sectionPtIndex;
};

#endif