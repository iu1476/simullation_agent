#ifndef edtKNewHatchCornerProc_h
#define edtKNewHatchCornerProc_h

//#include <edtKMeshEditProc.h>
#include <edtKModuleMeshEditProc.h>
#include <cowListInt.h>
#include <modCPickProcedure.h>
#include <cowListInt.h>
#include <omiBlkBitVect.h>

class gdyEditor;
class edtKCommandObj;
class pslBasicPickStep;
class SAMKCommandObj;
class modCYesNoStep;
class modCErrorStep;
class modCWarningStep;
//
// Class definition
//

class edtKCornerBracketProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKCornerBracketProc();
	~edtKCornerBracketProc();


protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);

	void StartErrorStep(const QString&, int seq);


	void StartPickStep(int);
	void ShowDialog();
	void GetRegion();
	
private:

	int TypeID;
	double radius;
	int nodesNumber;
	omuPrimTuple circleCenter;
	omuPrimTuple positiveExtend;
	omuPrimTuple twoArcsExtend;
	omuPrimTuple parabolaExtend;


	int selectNodes;

	QString tmpCmdString;
	QString cmdString;


private:
	// Data Members
	SAMKCommandObj* cmdObj; // 1896, 237
	modCDialogStep* ParamStep;
	pslBasicPickStep* PickStep[20]; // 1904, 238
	pslBasicPickStep* FirstPickStep; // 2064, 258
	//pslBasicPickStep2* BeamPickStep;
	modCYesNoStep* ElementConfirmStep; // 2072, 259
	modCErrorStep* ErrorStep; // 2080, 260
	modCWarningStep* WarningStep; // 2088, 261
	pslBasicPickStep* ToggleStep;
	int NodeNumber; // 2096, 524
	uint NodeIDs[3]; // 
	int MeshInstanceID; // 2180, 545
	bool intersectNode;
	enum
	{
		PickNodeEnm = 333,
		ElementConfirmEnm = 388,
		InvertedWarnEnm,
		BackupEnm,
		ErrorEnm
	};
};


#endif