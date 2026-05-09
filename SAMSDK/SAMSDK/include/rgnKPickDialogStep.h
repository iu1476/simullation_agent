/* -*- mode: c++ -*- */
#ifndef rgnKPickDialogStep_h
#define rgnKPickDialogStep_h

// Forward Declarations.

class pslPickStep;
class rgnKSelectSetStep;
class rgnKPickRegionStep;
class gcuScene;
class ftrFeatureList;
class gdyCompositeHitSet;
class modCDialogStep;
class rgnKDialogStep;

// Begin Local Includes

#include <modCFlipFlopStep.h>
#include <bdoTypes.h>
#include <rgnCTypes.h>
#include <rgnCRegionType.h>
#include <rgnKTypes.h>
#include <omuVarrayPtr.h>
#include <cowListInt.h>

// Enums

enum rgnKRgnStepEnm
{
	PICK_STEP = 1,
	INPUT_STEP = 2
};


class rgnKRegion;

// Class definition

class rgnKPickDialogStep : public modCFlipFlopStep
{
public:

	rgnKPickDialogStep(
		modCProcedure* proc,
		int seqNum,
		rgnCRegionTypeEnum en,
		bool stop_flip = false,
		bool commit_on_flip = false,
		bool askGeomMeshType = true,
		bool allow_nodes_by_domian = false,
		bool allowed_on_linked_part = false
	);

	virtual ~rgnKPickDialogStep();

	void SetNativePickPermission(bool tf);
	void SetStepPickSetNames(const QString& pickStepName, const QString& setStepName);
	void setOptBtnLabels(const QString& pickOptBtn, const QString& pickOptAlias,
		const QString& setOptBtn, const QString& setOptAlias);


	virtual int Backup();
	virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
	rgnKRgnStepEnm GetFlipped() const;
	pslPickStep* GetPickEntityStep();

	rgnKDialogStep* GetSelectSetStep() { return selSetStep; }
	rgnKPickRegionStep* GetPickRegionStep() { return pickRegionStep; }



protected:

	rgnKPickRegionStep* CreatePickStep(
		bool askGeomMeshType,
		bool allow_nodes_by_domian,
		bool allowed_on_linked_part = false
	) const;

	// Data members
	gcuScene* scene; 
	rgnCRegionTypeEnum pick_enum; 
	const ftrFeatureList* featureList; 

	rgnKDialogStep* selSetStep; 
	rgnKPickRegionStep* pickRegionStep; 
	static rgnKPickDialogStep* lastThis;
	static rgnKRgnStepEnm flipPrimaryStep;

};

#endif  // #ifdef rgnKPickDialogStep_h