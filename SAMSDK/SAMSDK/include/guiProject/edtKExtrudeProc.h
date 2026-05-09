#ifndef edtKNewExtrudeProc_h
#define edtKNewExtrudeProc_h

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

class edtKNewExtrudeProc : public edtKModuleMeshEditProc
{
public:
	// Constructors, Destructor
	edtKNewExtrudeProc();
	~edtKNewExtrudeProc();

	bmgMeshEditor* GetMeshEditor() const;

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);

	void HighlightRegions();
	void DehighlightRegions();

	void StartSelectStep(int);
	void ShowDialog();
	void GetData();
	void GetRegion();

	enum ExtrudeType
	{
		POINTTOLINE = 0,
	    LINETOSHELL,
		SHELLTOSOLID

	};
	
	QString typeName;
	omuPrimTuple equalDistance;
	int copyNumbers;

	int selectNumber;
	bool deleteBeam;


private:
	//void EqualPointToLine(const QString&, const QString&);
	//void UnEqualPointToLine(const QString&, const QString&);
	//void EqualLineToShell(const QString&, const QString&);
	//void UnEqualLineToShell(const QString&, const QString&);
	//void EqualShellToSolid(const QString&, const QString&);
	//void UnEqualShellToSolid(const QString&, const QString&);

	void createExtrude(const QString&, const QString&);

private:
	ftrPrimaryObject* _primObj;
	pslBasicPickStep* _meshStep;
	pslBasicPickStep* _nodeStep;
	pslBasicPickStep* PickStep[2];
	modCDialogStep* _paramStep;
	edtKCommandObj* _cmdObj; // 1912, 239
	QString tmpCmdString;
	QString cmdString;


};


#endif