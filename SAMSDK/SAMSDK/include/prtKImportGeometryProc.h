/* -*- mode: c++ -*- */
#ifndef prtKImportGeometryProc_h
#define prtKImportGeometryProc_h

//
// Begin Local Includes
//
#include <caxEnum.h>
#include <QString>
#include <gmlListComponent.h>
#include <gmlSketchRepository.h>
#include <modCPickProcedure.h>
#include <ptoKPartRepository.h>
#include <sktKSymConst.h>
#include <ptsKSymConst.h>
//
// Forward Declarations
//
class brpImportHolder;
class modCErrorStep;
class modCWarningStep;
class modCDialogStep;
class modCYesNoStep;
class omuPrimTuple;
class omuArguments;


//
// Class definition
//

class prtKImportGeometryProc : public modCPickProcedure
{
public:
	// Constructors, Destructor
	prtKImportGeometryProc(bool sketch);
	~prtKImportGeometryProc();

protected:
	virtual void InstallHook(const omuPrimitive*);
	virtual void StepTerminatedHook(const modCStep&);

	virtual QString Format()const = 0;
	virtual QString CADName()const = 0;
	virtual QString CADNameAndType();
	virtual omuArguments GetOpenFileArguments()const;

	const ptoKPartRepository& PartRepository()const;
	const gmlSketchRepository& SketchRepository()const;

	void SetDataFromDialog(int partNum, int seqNum,
		omuPrimTuple& optionData);
	void GetUserData(omuPrimTuple& userData);

	/// to be implemented by derived classes that need option data
	virtual void SetOptionData(omuPrimTuple& optionData);
	virtual void GetUserOptionData(omuPrimTuple& optionData);

	bool SendOpenFileCommandIfRequired(int errorStepNum, bool startErrorStep = true);
	bool SendSketchConstructorCommand();
	QString SendPartConstructorCommand(int partNum,
		const QString& localPartName);

	bool CheckDuplicateName(int warningStepNum);

	void DisplayError(const QString& errstring, int seqNum, bool ismodeless = false);
	void DisplayWarning(const QString& warnstring, int seqNum);
	void DisplayImportLogError(const QString& errstring, int seqNum, bool ismodeless = false);
	modCWarningStep* GetWarningStep() { return warningStep; }

	enum problemType {
		invalidType = 0,
		impreciseType,
		invalidAutoRepairType
	};

	void HighlightProblemEntities(const ptoKPart& part, problemType problem);

	QString fileName; // 1848, 231; 1856, 232
	QString partName; // 1864, 233; 1872, 234
	QString fileExtension; // 1880, 235; 1888, 236
	int space; // 1896, 474
	int rigidity;  // 1900, 475
	bool includeTwist; // 1904

	// Repair options
	bool convertToAnalytical; // 1905
	bool stitchEdges; // 1906
	//bool convertToPrecise;
	caxGMType shapeState; // 1908, 477

	bool importAll; // 1912
	bool combineBodies; // 1913
	bool stitchAfterCombine; // 1914
	double stitchTol; // 1920, 240 tol for stitched edges for both stitchEdges and stitchAfterCombine
	bool forsketch; // 1928
	bool importHighlight; // 1929
	bool importPartNum; // 1930
	bool useServer; // 1931


	double scaleFactor; // 1936, 242

	bool overwriteName; // 1944

public:

	modCDialogStep* importStep; // 1952, 244
	int scaleSource; // 1960, 490

protected:
	QString CreatePartName(bool skip); // skip first created name

private:
	bool CheckAndIssueMessage(const QString& newPartName);
	void CheckValidityAndPrintMessage(const QString& newPartName);

	void CreateCommandArguments(omuArguments& args);


	modCErrorStep* errorStep; // 1968, 246
	modCWarningStep* warningStep; // 1976, 247
	bool fileOpened; // 1984

protected:
	int partNum; // 1988, 497
	cowListString usedNames; // 1992
};

#endif // #ifdef prtKImportGeometryProc_h