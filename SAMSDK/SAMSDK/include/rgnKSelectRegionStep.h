/* -*- mode: c++ -*- */
#ifndef rgnKSelectRegionStep_h
#define rgnKSelectRegionStep_h

// Forward Declarations.

class pslPickStep;
class rgnKSelectSetStep;
class rgnKPickRegionStep;
class gcuScene;
class ftrFeatureList;
class gdyCompositeHitSet;

// Begin Local Includes

#include <modCFlipFlopStep.h>
#include <bdoTypes.h>
#include <rgnCTypes.h>
#include <rgnCRegionType.h>
#include <rgnKTypes.h>
#include <omuVarrayPtr.h>
#include <cowListInt.h>
#include <bmgMeshEditor.h>

// Enums

enum rgnKRegionStepEnm
{
	rgnK_PICK_STEP = 1,
	rgnK_SELECT_STEP = 2
};


class rgnKRegion;

// Class definition

class rgnKSelectRegionStep : public modCFlipFlopStep
{
public:

	rgnKSelectRegionStep(
		modCProcedure* proc,
		int seqNum,
		rgnCRegionTypeEnum en,
		bool stop_flip = false,
		bool commit_on_flip = false,
		bool askGeomMeshType = true,
		bool allow_nodes_by_domian = false,
		bool allowed_on_linked_part = false,
		bool pickOne = false,
		bool allow_user_set_name = false,
		const QString& prefix = QString(),
		bool disable_flip = true
	);

	virtual ~rgnKSelectRegionStep();

	void SetUnhighlightOnConfirm(bool tf);
	void SetPickOne(bool tf);
	void SetHighlightLevel(int highlightLevel);
	void SetNativePickPermission(bool tf);
	void AllowAnalyticRigidPicks(bool tf);
	void BypassSurfaceSideStep(bool tf);
	// This is a bit of a hack to work around a minor deficiency in the
	// modCSubProceduresHub class.  When the SubProcExecuteStep() method
	// is called, it does not retain a data member indicating whether or
	// not the cancel btn should be stippled.  In *this* class, we would
	// have no way of knowing which value was intended when we change from
	// selecting a named set to a pick set.  This interface gives us a way
	// of manipulating this behavior.
	void SetCancelAlwaysOff(bool tf = true) { cancelAlwaysOff = tf; }

	// Query for the current primary step
	static rgnKRegionStepEnm FlipPrimaryStep();

	// Get the set object
	QString RegionName();
	int RegionDim() const;
	int RegionSpace() const;
	int GetParentDim() const;
	bool HasBeamHit() const;
	bool IsDisjoint() const;
	cowListInt GetUniqueInstanceIds() const;
	const omuVarrayPtr& GetSelections() const;
	const gdyCompositeHitSet* ConstPickHitSet() const;
	int HitCount()const;

	QString GetTempCommandString() const; // returns command string
	QString GetCommandString() const; // returns command string

	// Set the step names. On intialization, the primary step will be
	// set to the set-selection step iff:
	//    a) there exists at least one user-defined set of an
	//       acceptable (i.e. elligible) type AND
	//    b) the last usage was the set-selection step
	// Otherwise, the primary step will be set to the pick step
	// There are two versions - the old version will be withdrawn at
	// some stage
	// a) Old version
	void SetStepNames(const QString& s1, const QString& s2);

	// b) New version handles swaps the steps internally based on
	//    set-elligibility & usafe-flip info
	void SetStepPickSetNames(const QString& pickStepName, const QString& setStepName);

	// New api to eliminate use of X resource strings in modes

	// Set prompts with single pick prompt
	void setPrompts(const QString& pickPrompt, const QString& setPromt);
	// Set prompts with two pick prompts
	void setPrompts(const QString& pickGeomPrompt, const QString& pickMeshPrompt, const QString& setPromt);

	// Method to set the prompt that will be displayed when the user has
	// to select for picking geometry or mesh
	void setGeomMeshPrompt(const QString& prompt);

	void setOptBtnLabels(const QString& pickOptBtn, const QString& pickOptAlias,
		const QString& setOptBtn, const QString& setOptAlias);


	virtual void StepValueChanged(const modCStep&);

	// reimplement backup so region selection can control backup
	virtual int Backup();

	void SetComputeSeq(bool flag);

	// This method may be called through the cancel-hooks of procedures
	// to unhighlight highlighted regions, if any. Client may choose to
	// defer refreshing the scene by setting argument to rgnKNoRefresh
	virtual void Unhighlight(rgnKDoRefreshEnm r = rgnK_Refresh);
	virtual void Highlight(rgnKDoRefreshEnm r = rgnK_Refresh);

	// This method will be called by the client using the
	// SelectRegionStep to check if there are any user-defined sets (or any/
	// eligible user-defined sets). Only if the method returns true will the
	// methods to get the region name, space etc. be called.
	// An eligible region is a set or a surface whose name will be shown
	// in the Region Selection dialog based on the region-type filter
	// provided by the client code
	bool RegionsExist();

	// This method is intended to be used by the procedure using this
	// step. The procedure in question does not have to be aware of
	// the specifics of the highlights and arrows present. It will
	// call this generic sounding method to clear the viewport when it
	// (i.e. the procedure) is done. Even the rgnKSelectRegionStep
	// does not have to be aware of the specifics and it calls the
	// Clear method on the picking step, which will clear the arrows
	// and highlights as required.
	virtual void ClearAll();

	// Method re-defined in this class to take care of unhighlighting
	// when the user decides to flip back to using Selection in the
	// Viewport
	virtual void Execute(const modCMethodFactory*, modCStepReceiver*);
	virtual void Done(modCMethod*);

	// Add data to the step's selection
	void AddPrevSelections(const rgnKRegion&);
	void AddPrevSelections(omuVarrayPtr& hitrecs,
		const QString& regionName = "", bool internal = false);

	// mesh picking option based on feature angle
	void AllowPickFacesByAngle(bool trf); // T = enable, F = disable

	// circumferential button displayed when picking wire regions
	void SetCircumferentialButton(bool trf); // T = enable, F = disable

	//  utility method to determine the setting for the static flipPrimaryStep
	rgnKRegionStepEnm GetFlipped() const;

	// give more control to caller
	pslPickStep* GetPickEntityStep();
	rgnKSelectSetStep* GetSelectSetStep() { return selSetStep; }
	rgnKPickRegionStep* GetPickRegionStep() { return pickRegionStep; }

	bool PickStepSelected() const;

	cowListInt InstanceIds(bool includeRefPoints = true) const;
	bmgMeshEditor* GetMeshEditor() const;
	void RefreshScene() const;

protected:

	/////////////////////////////////////////////////////
	// Utility Methods

	// Create steps using info held by class data members
	rgnKSelectSetStep* CreateSelectStep(
		bool allowed_on_linked_part = false,
		bool pickOne = false
	) const;

	rgnKPickRegionStep* CreatePickStep(
		bool askGeomMeshType,
		bool allow_nodes_by_domian,
		bool allowed_on_linked_part = false
	) const;

	/////////////////////////////////////////////////////////
	// Data members
	gcuScene* scene; // 192, 24
	rgnCRegionTypeEnum pick_enum; // 200, 50
	bool pickOne; // 204
	bool cancelAlwaysOff; // 205
	const ftrFeatureList* featureList; // 208, 26

	QString regionUserPrefix; // 216, 27; 224, 28
	rgnKSelectSetStep* selSetStep; // 232, 29
	rgnKPickRegionStep* pickRegionStep; // 240, 30

	//  static this pointer which is set on ctor and zeroed out on dtor
	//  used in procedures with multiple SelectRegionSteps to determine
	//  the prior step's flipPrimaryStep;
	static rgnKSelectRegionStep* lastThis;

	// Flag to determine whether the primary step (for the region selection
	// flip step) will be the picking step or the dialog step.
	static rgnKRegionStepEnm flipPrimaryStep;
};

#endif  // #ifdef rgnKSelectRegionStep_h