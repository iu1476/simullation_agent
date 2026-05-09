
#ifndef edtKSelectNodeProc_h
#define edtKSelectNodeProc_h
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

class edtKSelectNodeProc : public qreKQueryProc
{
public:

	// Constructors, Destructor
	edtKSelectNodeProc();
	~edtKSelectNodeProc();

protected:

	virtual void InstallHook(const omuPrimitive*);
	virtual void StepTerminatedHook(const modCStep&);

private:
	QString Nodeinfo;
	QString selectType;
	pslPickStep* _dotStep;  // 1872, 234

	pslPickStep* _prevDotStep; // 1880, 235

	modCErrorStep* _errorStep; // 1888, 236
	modCDialogStep *SelectNodeStep;

	void DisplayError(const QString& err_string);

	void CreatePickStep();

	void DisplayCoordinates(const QString& pttype, uint pointLabel);
};


#endif 