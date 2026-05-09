/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: dgbKDisplayGrpEditProc.h
// 
// Description:
//
//     
#ifndef dgbKDisplayGrpEditProch
#define dgbKDisplayGrpEditProch

//
// Begin Local Includes
//
#include <modCProcedure.h>


class SAMStringTarget;
class SAMIntTarget;

//
// Class definition
//

class dgbKDisplayGrpEditProc : public modCProcedure
{
public:

    dgbKDisplayGrpEditProc();
    ~dgbKDisplayGrpEditProc();

protected:

    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void CancelHook(const modCStep&);
    void ValueChangedHook(const modCStep&);
    int CancelOKHook(int unsavedGuiData, QString& outConfirmationMsg);

private:

    void  CleanUpSteps();

    SAMStringTarget* nameTgt;
    SAMIntTarget* modifiedTgt;
    SAMIntTarget* commandTgt;
};

#endif  // #ifdef dgbKDisplayGrpEditProch