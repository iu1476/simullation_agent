/* -*- mode: c++ -*- */
#ifndef sctKQueryProcedure_h
#define sctKQueryProcedure_h

// Begin Local Includes
#include <cowMapString2ListInt.h>
#include <gdyCompositeHitSet.h>
#include <modCPickProcedure.h>
#include <qreKQueryProc.h>

// Forward declarations
class modCErrorStep;
class pslPickStep;

class sctKQueryProcedure : public qreKQueryProc
{
public:
    sctKQueryProcedure();
    ~sctKQueryProcedure();

protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void StepAbortHook(const modCStep&);
    void BackupHook(const modCStep&);
    void CancelHook(const modCStep&);
    void DisplayError(const QString& err_string);

private:
    void ExecutePickStep();
	void PrintAssemblyPickedRegionInfo(const QString& sectionName, int elementCount, const QString& partname, bool& first);
	void PrintPartPickedRegionInfo();
    void ClearHighlights();

    pslPickStep* pickStep; // 1848, 231
    modCErrorStep* errorStep; // 1856, 232
    gdyCompositeHitSet leftoverHits; // 1864
    cowMapString2ListInt sectionNameToHitsMap; // 1928
};

#endif  // #ifdef sctKQueryProcedure_h