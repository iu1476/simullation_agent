/* -*- mode: c++ -*- */
#ifndef mgtProcedure_h
#define mgtProcedure_h

// Begin Local Includes
#include <sesCDisplayOptions.h>
#include <modCPickProcedure.h>

/* todo
#include <mgtQueryPropertyEditor.h>
*/

// Forward Declarations

class mgtCommandObj;
class modCErrorStep;
class gdyEditor;
class bmgMeshEditor;
class ptoKPart;

///////////////////////////////////////////////////////////////////////////////

class mgtProcedure : public modCPickProcedure
{
public:
    mgtProcedure();
    ~mgtProcedure();

protected:

    // Undefined copy and assignment
    mgtProcedure(mgtProcedure&);
    mgtProcedure& operator=(mgtProcedure&);

    void InstallHook(const omuPrimitive*) = 0;
    void StepTerminatedHook(const modCStep&) = 0;
    void ClearStepStk();

    void StartErrorStep(const QString& s, int seq);
    void StartWarningStep(const QString& s, int seq);

    gdyEditor* GetGdyEditor() const;
    bmgMeshEditor* GetMeshEditor() const;

    void DistinguishBackfaces(bool flag) const;
    void UpdateDisplayTS() const;
    /*todo
    void ShowArrows(mgtQueryPropertyEditor::mgtProcEnum procEnum, bool refresh = true);
    void ClearArrows(bool refresh = true);
    */
    bool CheckPartAndPostErrors(const ptoKPart* part, int seq);

    mgtCommandObj* cmdObj; // 1848, 231
    modCErrorStep* errorStep; // 1856, 232
    bool clearArrows; // 1864
};

#endif  // #ifdef mgtProcedure_h