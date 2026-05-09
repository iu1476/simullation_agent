#ifndef edtKNewBeamToPlateProc_h
#define edtKNewBeamToPlateProc_h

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

class edtKNewBeamToPlateProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKNewBeamToPlateProc();
	~edtKNewBeamToPlateProc();

	int autoType;
	int beamType;

	omuPrimTuple directionOfBeam;
	double webHeight;
	double PlateWidth;
	QString merge;
	double tolerance;


protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);

	//bool CheckClientData();
	void StartSelectStep();
	void ShowDialog();
	void GetRegion();
	
private:
	
	void CreatePlate(const QString&, const QString&);
	void CreatePlateInputParameter(const QString&, const QString&);

private:
	ftrPrimaryObject* _primObj;
	modCDialogStep* _paramStep;
	edtKCommandObj* _cmdObj; // 1912, 239

	pslBasicPickStep* _meshStep;


	QString tmpCmdString;
	QString cmdString;
};


#endif