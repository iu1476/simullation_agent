/* -*- mode: c++ -*- */
#ifndef asmKAssemblyProc_h
#define asmKAssemblyProc_h


// Begin Local Includes

#include <modCPickProcedure.h>
#include <gslPoint.h>
#include <gruDirectionArrow.h>
#include <cowListUint.h>

// End local includes

//
// Forward Declarations
//
class gdyEditor;
class gdyHitRecord;
class gdyDisplayRep;
class asoKSceneManager;
class asoKScene;
class asoKCommandObj;
class pslPickStep;
class asoFPartInstance;
class ftrFeatureList;
class modCErrorStep;
class modCWarningStep;

class asmKAssemblyProc : public modCPickProcedure
{
public:
    asmKAssemblyProc(asoKSceneManager* s);
    virtual ~asmKAssemblyProc();

protected:

    ////////////////
    // Required virtuals from the base class.

    virtual void InstallHook(const omuPrimitive*) = 0;
    virtual void StepTerminatedHook(const modCStep&);

    ///
    // Checks for any pre-requisites to use this procedure.
    //
    // erroStr - Error string to be populated if it voilated any
    //           pre-requisite.
    //
    // Return "false" if it voilated any pre-requisite.
    //
    virtual bool CheckPreRequisites(QString& errorStr);

    gdyEditor* AssemblyEditor() const;
    asoKScene* GetScene() const;
    void NotifyNewAssembly();
    asoKCommandObj* GetCommandObject() { return cmdObj; }

    // Gets the parent instance ids of a hitrecord
    cowListUint GetPartInstanceIds(gdyHitRecord* hit) const;
    int GetOwnerFeatId(gdyHitRecord* hit) const;

    void DisplayError(int seqNum, const QString& err_string);
    void DisplayWarningStep(int seqNum, const QString& warning_string);
    bool OkFromWarning()const;

    bool NeedsSideInfo(gdyHitRecord* hit) const;

    virtual void ClearHighlights() {};

private:
    asoKSceneManager* sm; // 1848, 231

    // Command Object
    asoKCommandObj* cmdObj; // 1856, 232
    modCErrorStep* _errorStep; // 1864, 233
    modCWarningStep* _warningStep; // 1872, 234
};

#endif  // #ifdef asmKAssemblyProc_h