/* -*- mode: c++ -*- */
#ifndef sctKCompositeLayupCreateProc_h
#define sctKCompositeLayupCreateProc_h

// Includes
// Forward Declarations
class modCStep;
class omuPrimitive;

// Begin local includes
#include <cowListInt.h>
#include <QString>
#include <sctKCompositeLayupProc.h>

class sctKCompositeLayupCreateProc : public sctKCompositeLayupProc
{
public:
    sctKCompositeLayupCreateProc();
    ~sctKCompositeLayupCreateProc();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    // void BackupHook(const modCStep&);
    // void OptionDataHook(const modCStep&);

private:
    modCDialogStep* createStep;   // 3272, 409 Create Feature dialog step
};

#endif  // #ifdef sctKCompositeLayupCreateProc_h