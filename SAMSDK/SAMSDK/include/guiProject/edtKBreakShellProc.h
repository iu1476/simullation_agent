#ifndef _edtKNewBreakElementsProc_H_
#define _edtKNewBreakElementsProc_H_
#include <edtKModuleMeshEditProc.h>
#include <cowListInt.h>
#include <omiBlkBitVect.h>
#include <QVector>

// Forward Declarations

class ftrPrimaryObject;
class ftrFeatureList;
class gdyEditor;
class bmgMeshEditor;
class edtKCommandObj;
class pslBasicPickStep;
class modCYesNoStep;
class modCErrorStep;
class modCWarningStep;
class rgnKBasicSelectRgnStep;
//
// Class definition
//

class edtKNewBreakElementsProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKNewBreakElementsProc();
	~edtKNewBreakElementsProc();

	int TypeID;
	QString EdgeType;

	int selectID;

	int deleteState;
	
	int NumberOfSelected;
	int NodeNumber;
protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);
	//void StepValueChanged(const modCStep&);

	//bool CheckClientData();
	void GetFirstSelect(int, int);

	void GetData();

private:
	void HighlightUnrefNodes(bool tf);
	void SendCommondOneSelect();
	void SendCommondTwoSeclect();
	void SendCommondThreeQuads();
	void StartSelectStep(int, int);
	void breakShell(const QString&, const QString&);
	void threeQuads(const QString&, const QString&, const QString&, const QString&);
	void breakShellAtEdge(const QString&, const QString&, const QString&, const QString&);
	
	cowListString CellLabels;
	cowListInt IDLabels;
	
	QString tmpObjStringFirst;
	QString elemSelStringFirst;

	QString tmpObjStringSecond;
	QString elemSelStringSecond;

	edtKCommandObj* _cmdObj; // 1912, 239
	rgnKBasicSelectRgnStep* selectStep;

	ftrPrimaryObject* _primObj;
	pslBasicPickStep* _pickStep;
	pslBasicPickStep* _eachStep[2];

	modCDialogStep* _paramStep;
};
#endif