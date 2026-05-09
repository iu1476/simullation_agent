#ifndef edtKSelectObjectProc_h_
#define edtKSelectObjectProc_h_

// Begin Local Includes
#include <edtKMeshEditProc.h>
#include <gdyCompositeHitSet.h>

// Forward Declarations
class edtKCommandObj;
class rgnKBasicSelectRgnStep;
class modCDialogStep;
class gdyCompositeHitSet;

class edtKSelectObjectProc : public edtKMeshEditProc
{
public:

	edtKSelectObjectProc();
	~edtKSelectObjectProc();

	QString elementType = "";
	QString selectedObject = "";

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);
	void StepValueChanged(const modCStep&);

private:
	void HighlightUnrefNodes(bool tf);

	void StartSelectStep();

	bool CheckReinforcements();


	void SendCommand();
	QString SendCommand(int type,int idx);

	cowListInt* selectedElemIds; // 1896, 237

	rgnKBasicSelectRgnStep* _selectStep; // 1904, 238

	edtKCommandObj* _cmdObj; // 1912, 239
	//edtKDeleteElementOpts* _highlightOpts; // 1920, 240
	// todo void* 1928, 241
	modCDialogStep* _paramStep;

	
};

#endif
