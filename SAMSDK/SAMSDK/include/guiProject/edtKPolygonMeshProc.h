#ifndef edtKNewPolygonMeshProc_h
#define edtKNewPolygonMeshProc_h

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

class edtKNewPolygonMeshProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKNewPolygonMeshProc();
	~edtKNewPolygonMeshProc();
	
	double meshSize;
	bool keepBoundary;
	bool deleteBeam;
	bool merge;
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
	void CreateMesh(const QString&, const QString&);

private:
	ftrPrimaryObject* _primObj;
	modCDialogStep* _paramStep;
	edtKCommandObj* _cmdObj; // 1912, 239
	

	pslBasicPickStep* _meshStep;

	QString tmpCmdString;
	QString cmdString;
};


#endif