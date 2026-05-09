/* -*- mode: c++ -*- */
#ifndef ftsKSketchProc_h
#define ftsKSketchProc_h


//
// Begin Local Includes
//
#include <ftsKFeatureProc.h>

//
// Constants
//


//
// Forward declare 
//

class modCErrorStep;
class skcKSketchToolsetStep;
class skcKPickStep;
class modCDialogStep;

//
// Class definition
//

class ftsKSketchProc : public ftsKFeatureProc
{
public:

	// Enums

	enum FeatureMode
	{
		SolidExtrude,
		SolidRevolve,
		SolidSweep,
		ShellExtrude,
		ShellRevolve,
		ShellSweep,
		ShellPlane,
		ShellPlaneAxial,
		WirePlane,
		WirePlaneAxial,
		CutExtrude,
		CutRevolve,
		CutAxial,
		PartitionFace,
		PartitionCell,
		AnalyticRigidSurfExtrude,
		AnalyticRigidSurfRevolve,
		AnalyticRigidSurf2DPlanar,
		AnalyticRigidSurfAxisym,
		ModifySketchSection,
		ModifySketchPath,
		None
	};

	enum ModifyOper
	{
		ModifySection,
		ModifyPath,
		ModifyNone
	};

	// Constructors, Destructor

	ftsKSketchProc(FeatureMode mode); // which sketch procedure to follow

	~ftsKSketchProc();

protected:
	//
	// Required virtuals from the base class.
	//
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void StepAbortHook(const modCStep&);
	void CancelHook(const modCStep&);
	int CancelOKHook(int unsavedGuiData, QString& outConfirmationMsg);
	int BackupOKHook(int unsavedGuiData, QString& outConfirmationMsg);
	virtual void AddSpecialOptions() {};

private:

	// special magic number for extract stage of a step
	enum {
		EXTRACT = 10101
	};
	bool GetCenterline(int seq); // for revolved features

	bool VerifySketch(int seq);
	static bool CallbackVerifySketch(modCProcedure* proc, int seq);
	void FeatureAbort();

	FeatureMode mode;
	ModifyOper oper;
	skcKSketchToolsetStep* sketchStep;


	skcKPickStep* pickLineStep;
	int centerlineId;
	bool needCenterline;
	bool warning_msg_required;

	static bool showWarning;
	modCDialogStep* monitorStep;

	modCErrorStep* errorStep;
};


#endif // #ifdef ftsKSketchProc_h