#ifndef edtKDetachProc_h
#define edtKDetachProc_h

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

class edtKDetachProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKDetachProc();
	~edtKDetachProc();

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
	
	void CreateDetach(const QString&, const QString&);
	

private:
	ftrPrimaryObject* _primObj;
	modCDialogStep* _paramStep;
	edtKCommandObj* _cmdObj; // 1912, 239

	pslBasicPickStep* _meshStep;


	QString tmpCmdString;
	QString cmdString;
};


#endif