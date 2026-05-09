/* -*- mode: c++ -*- */
#ifndef rgnKCreateSetProc_h
#define rgnKCreateSetProc_h

//
// Begin Local Includes
//
#include <rgnKRegionProc.h>

//
// Forward Declarations
//
class modCDialogStep;
class modCErrorStep;
class pslPickStep;
class rgnKPickDialogStep;

//
// Class definition
//
class rgnKCreateSetProc : public rgnKRegionProc
{
public:
    // Constructors, Destructor
    rgnKCreateSetProc();
    ~rgnKCreateSetProc();

    // Member functions
protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void BackupHook(const modCStep& step);

    void DisplayError(const QString& err_string, int seqNum);
    void StartPickStep();

private:
    // Data Members
    int setType; // 1928, 482
	QString value;
    modCDialogStep* setNameStep; // 1936, 242
	rgnKPickDialogStep* compositeStep; // 1944, 243
    modCErrorStep* errorStep; // 1952, 244
	pslPickStep *pickSetStep;

};
#endif  // #ifdef rgnKCreateSetProc_h