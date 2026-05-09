/* -*- mode: c++ -*- */
#ifndef edtKModuleMeshEditProc_h
#define edtKModuleMeshEditProc_h

//
// Begin Local Includes
//
#include <edtKMeshEditProc.h>
#include <omuVarrayPtr.h>
//
// Constants
//
class modCStep;
class modCIntStep;
class modCFloatStep;
class modCChoiceMenuStep;
class modCWarningStep;
class modCDialogStep;

class ftrFeature;
class ftrFeatureList;
class ftrEvaluatedRep;
class ftrPrimaryObject;

class pslPickStep;

class gdyDisplayRep;
class gdyEditor;
class gdyCompositeHitSet;
class gdyHitRecord;
class bmgMeshEditor;
class bmeMesh;
class rgnKSelectRegionStep;

//
// Class definition
//

class edtKModuleMeshEditProc : public edtKMeshEditProc
{
public:
	// Constructors, Destructor
	edtKModuleMeshEditProc();
	virtual ~edtKModuleMeshEditProc();

protected:

	bool CheckClientData();
	bool CheckPOAndPostErrors(int errorSeq, bool allowNative = false, bool allowLW = false);


};

#endif  // #ifdef edtKModuleMeshEditProc_h