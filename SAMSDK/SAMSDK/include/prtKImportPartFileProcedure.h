/* -*- mode: c++ -*- */
#ifndef prtKImportPartFileProcedure_h
#define prtKImportPartFileProcedure_h

//
// Begin Local Includes
//
#include <prtKPartProcedure.h>
#include <cowListString.h>
#include <cowListUint.h>
//
// Forward Declarations
//
class modCDialogStep;
class edtKCommandObj;

//
// Class definition
//

class prtKImportPartFileProcedure : public prtKPartProcedure
{
public:
	// Constructors, Destructor
	prtKImportPartFileProcedure();
	~prtKImportPartFileProcedure();

protected:
	void InstallHook(const omuPrimitive*);
	void StepTerminatedHook(const modCStep&);

private:

	void IssueTheCommand();

	modCDialogStep* PartStep; // 1848, 231
	QString filePath;
	QString fileName;
	QString suffixValue;
	double globalElemSize;
	int isQuadratic;
	edtKCommandObj *cmdObj;
	
};

#endif  