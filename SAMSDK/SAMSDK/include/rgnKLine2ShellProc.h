/* -*- mode: c++ -*- */
#ifndef rgnKLine2ShellProc_h
#define rgnKLine2ShellProc_h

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
class pslPickStep;

//
//this class only for test
// Class definition  
//
class rgnKLine2ShellProc : public rgnKRegionProc
{
public:

    // Constructors, Destructor
    rgnKLine2ShellProc(bool editing = true);
    virtual ~rgnKLine2ShellProc();

protected:

    // Member functions
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void CancelHook(const modCStep&);
    void BackupHook(const modCStep&);
private:

    // Step terminated methods
    void StartPickRegionStep();
    void DisplayError(const QString& err_string, int seqNum);


    ////////////////////////////////////////////////////////////////////////
    // Data Members
    bool _isMeshSurf; // 1929 1: Mesh Surface 0: Geometric Surface

    modCDialogStep* dialogStep; // 1936, 242
    pslPickStep* pickStep; // 1952, 244

    QString setName; // 1960, 245; 1968, 246 Surface name
    modCErrorStep* errorStep; // 1976, 247

    bool _showIsolines; // 1984
};

#endif  // #ifdef rgnKLine2ShellProc_h