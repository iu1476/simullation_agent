#ifndef edtKBreakBeamProc_h
#define edtKBreakBeamProc_h

//#include <modCPickProcedure.h>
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

class edtKBreakBeamProc : public edtKModuleMeshEditProc 
{
public:
	// Constructors, Destructor
	edtKBreakBeamProc();
	~edtKBreakBeamProc();

	bmgMeshEditor* GetMeshEditor() const;

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);

	void HighlightRegions();
	void DehighlightRegions();

	//bool CheckClientData();
	void StartSelectStep();
	void ShowDialog();
	
private:
	
	void SendCommand();
	void BeamSplit(const QString& tmpObjString, const QString& elemSelString);

private:
	ftrPrimaryObject* _primObj;
	modCDialogStep* _paramStep;
	edtKCommandObj* _cmdObj; // 1912, 239

	pslBasicPickStep* _meshStep;

	int _breakType;
	int _breakNumber;
	double _breakLength;
	double _breakDistance;
	double _breakRatio;
	int _breakRadioButton;
	QString _breakNodes;
	int _proNode;
	QString _breakMerge;
	double _breakTol;

	QString tmpCmdString;
	QString cmdString;
};


#endif