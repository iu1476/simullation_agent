/* -*- mode: c++ -*- */
#ifndef qreKP2PDistanceProc_h
#define qreKP2PDistanceProc_h

#include <edtKMeshEditProc.h>

class gdyEditor;
class modCErrorStep;
class pslPickStep;
class gdyHitRecord;
class gslPoint;
class pslBasicPickStep;



class qreKP2PDistanceProc : public edtKMeshEditProc
{
public:
	qreKP2PDistanceProc();
	~qreKP2PDistanceProc();

protected:
	virtual void InstallHook(const omuPrimitive*);
	virtual void StepTerminatedHook(const modCStep&);
	void CancelHook(const modCStep&);
	void BackupHook(const modCStep&);
	void ClearStepStk();
	void StartPickStep(int num);
	void getNodeinfo(int);

private:

	pslBasicPickStep* PickStep[2]; 
	modCErrorStep* ErrorStep; 

	int nodeNumber; 
	float dx, dy, dz;
	bool isFirstPick = true;
	gdyCompositeHitSet* lasthits;

	enum
	{
		BackupEnm,
		ErrorEnm
	};

	
};


#endif  // #ifdef qreKP2PDistanceProc_h