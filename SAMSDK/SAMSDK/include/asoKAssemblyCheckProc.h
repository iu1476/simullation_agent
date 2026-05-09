/* -*- mode: c++ -*- */
#ifndef asoKAssemblyCheckProc_h
#define asoKAssemblyCheckProc_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


//
// Constants
//

//
// Begin Local Includes
//
#include <modCProcedure.h>
#include <ptoKPartRepository.h>

//
// Forward Declarations
//
class modCDialogStep;
class asoKEditor;
class asoKSceneManager;
class modCErrorStep;
class modCWarningStep;
class asoKAssembly;

//
// Class definition
//

class asoKAssemblyCheckProc : public modCProcedure
{
public:
    asoKAssemblyCheckProc(asoKSceneManager*);
    ~asoKAssemblyCheckProc();

    // Member functions
protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);

private:
    /// Issue regenerate command
    /// Warn user if parts needed for instances were deleted
    /// If warning, do not regenerate yet
    void WarnAndRegenerate(const asoKAssembly& assy, bool warn);
    void DisplayAssemblyIfRequired();
    modCErrorStep* ErrorStep(const QString& errorMsg, int stepSeq);

private:
    QString _selPartName; // 
    bool _lightweight;
    modCDialogStep* dialogStep; // 1840, 230
    asoKSceneManager* sceneManager; // 1848, 231
    modCErrorStep* errorStep; // 1856, 232
    modCErrorStep* warningStep; // 1864, 233
    modCWarningStep* invalidGeometryWarningStep; // 1872, 234
    cowListString partNames; // 1880
};

#endif  // #ifdef asoKAssemblyCheckProc_h