#ifndef edtKNewEdgeToBeamProc_h
#define edtKNewEdgeToBeamProc_h

#include <edtKModuleMeshEditProc.h>
#include <cowListInt.h>
#include <omiBlkBitVect.h>

class ftrPrimaryObject;
class ftrFeatureList;
class gdyEditor;
class bmgMeshEditor;
class edtKCommandObj;
class pslBasicPickStep;

//
// Class definition
//

class edtKNewEdgeToBeamProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKNewEdgeToBeamProc();
	~edtKNewEdgeToBeamProc();

	int TypeID;
	int EqualDistanceState;
	int unEqualDistanceState;
	QString EqualDistance;
	int copyNumbers;
	QString unEqualDistance;
	int orientationID;

	int NodeNumber;
	int deleteBeam;

	cowListFloat distanceList;
	cowListFloat unequalDistances;

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);

	//bool CheckClientData();
	void StartSelectStep();
	
	void GetRegion();
	
private:
	
	void CreateBeam(const QString&, const QString&);
	

private:
	modCDialogStep* _paramStep;
	edtKCommandObj* _cmdObj; // 1912, 239

	pslBasicPickStep* _meshStep;


	QString tmpCmdString;
	QString cmdString;
};


#endif