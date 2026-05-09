
#ifndef edtKSelectElementProc_h
#define edtKSelectElementProc_h
#include <qreKQueryProc.h>

class gdyEditor;

class modCErrorStep;
class pslPickStep;
class gdyHitRecord;
class gslPoint;
class modCDialogStep;

//
// Class definition
//

class edtKSelectElementProc : public qreKQueryProc
{
public:

	// Constructors, Destructor
	edtKSelectElementProc();
	~edtKSelectElementProc();

protected:

	virtual void InstallHook(const omuPrimitive*);
	virtual void StepTerminatedHook(const modCStep&);

private:

	QString Elementinfo;
	QString selectType;
	pslPickStep* _dotStep;  // 1872, 234

	pslPickStep* _prevDotStep; // 1880, 235

	modCErrorStep* _errorStep; // 1888, 236
	modCDialogStep *SelectElementStep;

	void DisplayError(const QString& err_string);

	void CreatePickStep();

	void DisplayElementlabels(const QString& pttype, uint elementLabel);
};


#endif 