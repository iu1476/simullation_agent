/* -*- mode: c++ -*- */
#ifndef rgnKSurfaceProc_h
#define rgnKSurfaceProc_h

//
// Begin Local Includes
//
#include <rgnKRegionProc.h>
#include <cowListInt.h>
#include <omuVarrayInt.h>

//
// Forward Declarations
//
class modCDialogStep;
class modCErrorStep;
class rgnKPickRegionStep;
class rgnKElementToSurfStep;

//
// Class definition
//
class rgnKSurfaceProc : public rgnKRegionProc
{
public:

    // Constructors, Destructor
    rgnKSurfaceProc(bool editing = true);
    virtual ~rgnKSurfaceProc();

protected:

    // Member functions
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void CancelHook(const modCStep&);
    void BackupHook(const modCStep&);
private:

    void StartPickRegionStep();
	void StartSelectSetsStep();
    void DisplayError(const QString& err_string, int seqNum);
	void ProcessSelectionData(rgnKElementToSurfStep* step, QString& surfaceName);
	cowListInt GetIds(const ftrFeatureList&) const;


    ////////////////////////////////////////////////////////////////////////
    // Data Members
    bool _editing; // 1928
    bool _isMeshSurf; // 1929 1: Mesh Surface 0: Geometric Surface
    int _selType;

    modCDialogStep* _surfNameStep; // 1936, 242
    rgnKPickRegionStep* pickRegionStep; // 1952, 244
	rgnKElementToSurfStep* setStep;

    QString _surfaceName; // 1960, 245; 1968, 246 Surface name
    modCErrorStep* errorStep; // 1976, 247

    bool _showIsolines; // 1984
};

#endif  // #ifdef rgnKSurfaceProc_h