/* -*- mode: c++ -*- */
#ifndef lbiLoadContourDisplayProc_h
#define lbiLoadContourDisplayProc_h

#include <modCProcedure.h>
//
// Forward Declarations
//
class modCDialogStep;
class modCErrorStep;

//
// Class definition
//
class lbiLoadContourDisplayProc : public modCProcedure
{
public:
    // Constructors, Destructor
    lbiLoadContourDisplayProc();
    ~lbiLoadContourDisplayProc();


    // Member functions
protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void BackupHook(const modCStep& step);
	void CancelHook(const  modCStep& CurrentStep);
    void DisplayError(const QString& err_string, int seqNum);

private:
    void StartDialogStep();



private:
 
    modCDialogStep* dialogStep; 
};
#endif  // #ifdef lbiLoadContourDisplayProc_h