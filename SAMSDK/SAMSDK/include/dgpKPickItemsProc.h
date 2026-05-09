/* -*- mode: c++ -*- */
#ifndef dgpKPickItemsProc_h
#define dgpKPickItemsProc_h

//
// Begin Local Includes
//

#include <cowMapString2ListString.h>
#include <omuPrimList.h>
#include <brpHitRecord.h>
#include <gdyCompositeHit.h>
#include <modCPickProcedure.h>

//
// Forward Declarations
//
class gcuGeomCommandObj;
class gdyCompositeHitSet;
class pslPickStep;


//
// Class definition
//
class dgpKPickItemsProc : public modCPickProcedure
{
public:
	// Constructors, Destructor
	dgpKPickItemsProc();

	// Member functions
protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void ValueChangedHook(const modCStep&);

private:
	cowMapString2ListString CoordsExpFromHitSet(
		gdyCompositeHitSet* hitSet);

	cowMapString2ListString ExtractNodeListFromHitSet(
		gdyCompositeHitSet* hitSet);

	cowMapString2ListString ExtractElementListFromHitSet(
		gdyCompositeHitSet* hitSet);

	void InitializePickNodesStep(
		omuPrimList& modelLabelList);

	void InitializePickElementsStep(
		omuPrimList& modelLabelList);

	void InitializePickMeshStep(
		omuPrimList& modelLabelList,
		gdyCompHitType);

	void InitializePickGeometryStep(
		omuPrimList& modelLabelList,
		gdyCompHitType);

	void InitializePickDatumStep(
		omuPrimList& modelLabelList,
		gdyCompHitType);

	void InitializePickAttachmentsStep(
		omuPrimList& modelLabelList);

	void InitializePickInstancesStep(
		omuPrimList& modelLabelList);

	void SetPickExp();
	void CacheSelections();
	bool VerifyDatumHits(const gdyCompositeHitSet*);
	void CreateDatumSequences(const gcuGeomCommandObj&,
		const gdyCompositeHitSet*,
		QString& cmd1, // initialization string
		QString& cmd2); // sequence

	void CreateInstanceSequences(const gcuGeomCommandObj&,
		const gdyCompositeHitSet*,
		QString& cmd1, // initialization string
		QString& cmd2); // sequence


	void ModifySelectedAttachments(const gdyCompositeHitSet*);

	pslPickStep* pickStep; // 1848, 231
	bool pickStepForDg;
};

#endif // #ifdef dgpKPickItemsProc_h