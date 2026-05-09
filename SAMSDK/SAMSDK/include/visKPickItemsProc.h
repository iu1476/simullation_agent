/* -*- mode: c++ -*- */
#ifndef visKPickItemsProc_h
#define visKPickItemsProc_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: visKPickItemsProc.h
// 
// Description:
//
//    This file contains the definition of the visKPickItemsProc class.
//    This class will implement a procedure for picking elements/nodes in
//    the visualization module.

//
// Begin Local Includes
//
#include <visKPickProc.h>
#include <omuPrimTuple.h>
#include <gdyTypes.h>
#include <gdyCompositeHit.h>
#include <dgbCEnums.h>
#include <odiKBaseInstanceShortcut.h>

//
// Forward Declarations
//

class visKPickItemsStep;
class rgnCSetData;

//
// Class definition
//
class visKPickItemsProc : public visKPickProc
{
public:
	// Constructors, Destructor
	visKPickItemsProc();
	virtual ~visKPickItemsProc();
	// Member functions

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void ValueChangedHook(const modCStep&);

private:
	void CoordsExpFromHitSet(
		gdyCompositeHitSet* hitSet, omuPrimTuple& tup);

	void ExtractPartInstFromHitSet(
		gdyCompositeHitSet* hitSet, omuPrimTuple& tup);

	void ExtractCsysFromHitSet(
		gdyCompositeHitSet* hitSet, omuPrimTuple& tup);

	void ExtractPickExpFromHitSet(
		gdyCompositeHitSet* hitSet, omuPrimTuple& tup);

	void InitializePickStep(
		omuPrimTuple& pickExp,
		gdyHitRecType hitType,
		gdyCompHitType compHitType);

	void UpdateSetHighlightList(gdyCompositeHitSet& hitset,
		const rgnCSetData& setData,
		dgbCHighlightMethodEnm highMethod
	) const;
	void UpdateDGHighlightList(gdyCompositeHitSet& hitset,
		const cowListString& labelList
	) const;
	void UpdateLabelHighlightList(gdyCompositeHitSet& hitset,
		const cowListString& labelList,
		odiKBaseInstanceShortcut piSC,
		dgbCHighlightMethodEnm highMethod
	) const;

	void SetPickExp();

	visKPickItemsStep* pickStep; // 1872, 234
	bool pickStepForDg; // 1880
	bool modeHasAlreadyEnded; // 1881
	bool m_hiliteFreeBodyElems; // 1882
};

#endif  // #ifdef visKPickItemsProc_h